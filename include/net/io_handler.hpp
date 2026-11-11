#pragma once
#include <cstdint>
#include <functional>
#include <iostream>
#include <memory>
#include <expected>

#include "connection.hpp"
#include "http.hpp"
#include "parser_io_mediator.hpp"
#include "socket.hpp"

#ifdef _WIN32

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#pragma comment(lib, "Ws2_32.lib")

#endif



namespace StreamBits::Net {

  using MessageCallback = std::function<void (Connection& connection, std::string&)>;
  using ParserStateCallback = std::function<Util::HttpParserIo::ParserCommands (Connection& connection)>;

  constexpr char RESPONSE_MESSAGE[] =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/plain\r\n"
    "Content-Length: 17\r\n"
    "Connection: close\r\n"
    "\r\n"
    "Hello from Server";

  constexpr size_t RESPONSE_MESSAGE_SIZE = sizeof(RESPONSE_MESSAGE) - 1;

  constexpr uint16_t DEFAULT_TCP_PORT = 8080;

  class IoFacadeIoHandler {

  public:

    static std::expected<IoFacadeIoHandler, Socket::Error> Create(std::uint16_t port_number = 8080, std::size_t default_buffer_size = Http::DEFAULT_BUFFER_SIZE);
    void RunSocket();
    void SetOnReceive(MessageCallback&& msg);
    void SetOnResponse(MessageCallback&& msg);
    ~IoFacadeIoHandler();
    IoFacadeIoHandler(const IoFacadeIoHandler&) = delete;
    IoFacadeIoHandler& operator=(const IoFacadeIoHandler&) = delete;

    IoFacadeIoHandler(IoFacadeIoHandler&& io) noexcept;
    IoFacadeIoHandler& operator=(IoFacadeIoHandler&& io) noexcept;
    void SetParserStateCallback(ParserStateCallback&&);

  private:

    explicit IoFacadeIoHandler(std::uint16_t port_number = DEFAULT_TCP_PORT,
                       std::size_t default_buffer_size = Http::DEFAULT_BUFFER_SIZE,
                       ParserStateCallback&& parser_state_callback = nullptr) :
      m_port_number(port_number),
      m_buffer_size(default_buffer_size),
      m_buffer(std::make_unique<char[]>(default_buffer_size)),
      m_get_parser_state_callback(parser_state_callback) {
    }

    void Release() noexcept;

    std::expected<void, Socket::Error> OpenSocket();
    std::expected<void, Socket::Error> ConfigureSocket();

    std::uint16_t m_port_number;
    std::size_t m_buffer_size;
    std::unique_ptr<char[]> m_buffer;
    MessageCallback m_on_received_message; // callback for when the message arrives
    MessageCallback m_on_response_message; // callback for responding the request
    ParserStateCallback m_get_parser_state_callback; // callback for requesting to the parser if the handle must go for another call for more text

#ifdef _WIN32

    SOCKET m_listener_socket = INVALID_SOCKET;
    HANDLE m_iocp = nullptr;
    WSADATA m_wsa_data = { 0 };
    BOOL m_wsa_started = false;

#endif




    void ProcessRequest();

  };



}
