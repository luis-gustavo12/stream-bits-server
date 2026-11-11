#include "net/stream_bits_tcp.hpp"

namespace StreamBits::Net {
  std::optional<TcpHandler> TcpHandler::Create(uint16_t port_number) noexcept {

    auto connection = Connection::Create();

    if (!connection) {
      // TODO: log general error message
      return std::nullopt;
    }

    auto io_handler = IoFacadeIoHandler::Create(port_number);

    if (!io_handler)
      return std::nullopt;

    Http::Parser* parser = connection.value().GetParser();

    io_handler->SetOnReceive([](const Connection& conn, const std::string& buffer) {

      conn.GetParser()->Increment(buffer);

    });

    io_handler->SetParserStateCallback([](const Connection& conn) {

      if (conn.GetParser()->HasParserFinished())
        return Util::HttpParserIo::ParserCommands::Stop;

      return Util::HttpParserIo::ParserCommands::Continue;
    });

    return TcpHandler(std::move(io_handler.value()));

  }

  void TcpHandler::Run() {
    m_io_handler.RunSocket();
  }
}
