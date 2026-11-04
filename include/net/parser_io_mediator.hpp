#pragma once



namespace StreamBits::Net::Util::HttpParserIo {

  // This is basically a mediator between IoHandler and HttpParser.
  // It tells weather the Io should keep polling more values, or finish.
  enum class ParserCommands {
    Idle, // Parser has no state
    Continue,
    Stop,
  };



}