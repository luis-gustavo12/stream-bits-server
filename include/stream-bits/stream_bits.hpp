#pragma once

#include <expected>

namespace StreamBits {


  enum class ServerError {
    InvalidPort,
    MessageFailed,
    Other
  };

  class Server {

  public:

    Server() = default;

    static std::expected<Server, ServerError> Init([[maybe_unused]] int port) {

      return Server();
    }

  };


}


