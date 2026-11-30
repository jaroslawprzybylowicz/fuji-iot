// Copyright 2020 Fuji-Iot authors. All rights reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//    http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <csignal>
#include <memory>
#include <string>

#include "absl/strings/str_format.h"
#include "absl/time/clock.h"
#include "absl/time/time.h"
#include "controller/fuji_ac_controller.grpc.pb.h"
#include "controller/fuji_ac_controller.h"
#include "controller/fuji_ac_serial_interface.h"
#include "controller/fuji_ac_serial_reader.h"
#include "gflags/gflags.h"
#include "glog/logging.h"
#include "grpcpp/grpcpp.h"
#include "sim/fuji_ac_unit_sim.h"

DEFINE_string(serial_port, "/dev/ttyAMA0",
              "Port to use with AC Unit communication");
DEFINE_bool(sim, false, "If true uses simulated AC Unit.");
DEFINE_string(bind_address, "",
              "Specifies bind address, all interfaces by default");
DEFINE_int32(bind_port, 12345, "Specifies bind port");

namespace fuji_iot {

class SimSerialAdapter final : public FujiAcSerialInterface {
 public:
  void WriteControllerFrame(const FujiControllerFrame &frame) override {
    sim_.PushControllerFrame(frame);
  }

  absl::optional<FujiMasterFrame> ReadMasterFrame() override {
    absl::SleepFor(absl::Seconds(1));
    return sim_.GetNextMasterFrame();
  }

 private:
  sim::FujiAcUnitSim sim_;
};

class FujiACControllerServiceImpl final
    : public proto::FujiACControllerService::Service {
 public:
  explicit FujiACControllerServiceImpl(FujiAcController *controller)
      : controller_(controller) {}

  ::grpc::Status GetStatus(::grpc::ServerContext *context,
                           const proto::StatusRequest *request,
                           proto::StatusResponse *response) override {
    VLOG(3) << "GetStatus query";
    auto state = controller_->GetStatus();
    VLOG(3) << "Responding with state: " << state.DebugString();
    *response->mutable_state() = state;
    return ::grpc::Status::OK;
  }

  ::grpc::Status Update(::grpc::ServerContext *context,
                        const proto::UpdateRequest *request,
                        proto::StatusResponse *response) override {
    LOG(INFO) << "Update query request: " << request->DebugString();
    auto status = controller_->Update(request->new_state());
    if (status.ok()) {
      LOG(INFO) << "Update successful";
      *response->mutable_state() = controller_->GetStatus();
      return ::grpc::Status::OK;
    }
    LOG(ERROR) << "Update failed: " << status;
    return ::grpc::Status(grpc::StatusCode::INTERNAL,
                          "Failed to update the controller.");
  }

 private:
  FujiAcController *controller_;
};

// Will run server with either real controller or simulated one based on --sim
// flag.
void RunServer() {
  // Block SIGINT/SIGTERM before spawning controller or gRPC threads so all
  // worker threads inherit the mask and sigwait() handles shutdown cleanly.
  sigset_t sigset;
  sigemptyset(&sigset);
  sigaddset(&sigset, SIGINT);
  sigaddset(&sigset, SIGTERM);
  pthread_sigmask(SIG_BLOCK, &sigset, nullptr);

  std::unique_ptr<FujiAcSerialInterface> serial;
  if (FLAGS_sim) {
    serial = std::make_unique<SimSerialAdapter>();
  } else {
    serial = FujiAcSerialReader::Build(FLAGS_serial_port);
  }

  FujiAcController controller(serial.get());
  FujiACControllerServiceImpl service(&controller);

  std::string server_address =
      absl::StrFormat("%s:%d", FLAGS_bind_address, FLAGS_bind_port);
  grpc::ServerBuilder builder;
  builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());
  builder.RegisterService(&service);
  std::unique_ptr<grpc::Server> server(builder.BuildAndStart());
  if (server == nullptr) {
    controller.Shutdown();
    LOG(FATAL) << "Failed to create server";
  }

  LOG(INFO) << "Server listening on " << server_address;
  int sig = 0;
  sigwait(&sigset, &sig);
  LOG(INFO) << "Received signal " << sig << ", shutting down";
  server->Shutdown();
  server->Wait();
  controller.Shutdown();
}

}  // namespace fuji_iot

int main(int argc, char **argv) {
  google::ParseCommandLineFlags(&argc, &argv, false);
  google::InitGoogleLogging(argv[0]);
  fuji_iot::RunServer();
  return 0;
}
