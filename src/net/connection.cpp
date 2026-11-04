#include "net/connection.hpp"

std::optional<StreamBits::Net::Connection> StreamBits::Net::Connection::Create(uint16_t port_number, uint16_t default_buffer_size) noexcept {

  auto io_handler = IoFacadeIoHandler::Create(
    port_number, default_buffer_size
    );


  if (!io_handler) {
    // TODO: create logging message here
    return std::nullopt;
  }

  auto http_parser = std::make_unique<Http::Parser>();
  Http::Parser* parser = http_parser.get();

  io_handler->SetOnReceive([parser](const std::string& buffer) {

    parser->Increment(buffer);

  });

  io_handler->SetParserStateCallback([parser]() {

    auto state = parser->GetParserState();
    switch (state) {
    case Http::Parser::Begin:
      return Util::HttpParserIo::ParserCommands::Continue;
    case Http::Parser::Finished:
      return Util::HttpParserIo::ParserCommands::Stop;
      break;
    }

    return Util::HttpParserIo::ParserCommands::Stop;
  });

  return Connection(
    std::move(http_parser),
    std::make_unique<IoFacadeIoHandler>(std::move(io_handler.value()))
  );

}
