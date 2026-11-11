#include "net/connection.hpp"

std::optional<StreamBits::Net::Connection> StreamBits::Net::Connection::Create() noexcept {

  auto http_parser = std::make_unique<Http::Parser>();

  return Connection(
    std::move(http_parser)
  );

}
