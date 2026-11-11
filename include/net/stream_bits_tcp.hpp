#pragma once
#include <cstdint>
#include <optional>
#include "io_handler.hpp"


namespace StreamBits::Net {

  class TcpHandler {

  public:

    static std::optional<TcpHandler> Create(uint16_t port_number) noexcept;

    void Run();

  private:

    explicit TcpHandler(IoFacadeIoHandler&& io) :
      m_io_handler(std::move(io)) {}

    IoFacadeIoHandler m_io_handler;



  };





}



