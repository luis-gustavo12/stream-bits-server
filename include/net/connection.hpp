#pragma once
#include <memory>
#include <optional>

#include "http.hpp"



namespace StreamBits::Net {
  /**
   * This is the class that will wrap both the OS abstraction and HTTP parser.
   */
  class Connection {

    std::unique_ptr<Http::Parser> m_parser;

  public:
    static std::optional<Connection> Create(
    ) noexcept;

    [[nodiscard]] Http::Parser* GetParser() const noexcept {
      return m_parser.get();
    }

  private:

    explicit Connection(std::unique_ptr<Http::Parser>&& parser) :
      m_parser(
        std::move(parser)
        ) {
    }


  };



}
