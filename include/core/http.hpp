#pragma once
#include <array>
#include <string>
#include <cstdint>
#include <iostream>
#include <vector>

#include "util.hpp"

namespace StreamBits::Http {

  constexpr uint32_t DEFAULT_BUFFER_SIZE = 1024;
  constexpr uint32_t MAX_HEADERS = 126;

  /**
   * Inspired on picohttpparser implementation.
   * This represents the span of the headers pair and value
   */
  struct HeaderPairSpan {

    uint32_t name_offset = 0, name_length = 0;
    uint32_t value_offset = 0, value_length = 0;

    void Clear() {
      name_offset = 0;
      name_length = 0;
      value_offset = 0;
      value_length = 0;
    }

  };

  struct Config {

    uint16_t buffer_size;

  };

  struct Request {

    explicit Request() = default;

    Util::Net::Methods m_request_method = Util::Net::Methods::Unknown;
    std::string m_target_path;
    std::string m_protocol_version;
    std::string m_host;
    std::array<HeaderPairSpan, MAX_HEADERS> headers;
    std::size_t headers_count = 0;

    void Print(const std::string_view buffer) const {

      std::size_t count = 0;

      for (std::size_t i = 0; i < headers_count; i++) {

        const auto& h = headers[i];

        const auto name_view = buffer.substr(h.name_offset, h.name_length);
        const auto value_view = buffer.substr(h.value_offset, h.value_length);

        std::cout << "Name [" << name_view << "] value: [" << value_view << "]\n";
        std::cout << "Count: " <<count++ << "\n";

      }
    }

  };

  /*
   *
   *   This is the http parser. Since both Linux, Windows and even Unix don't give the entire
   * String from request, it's needed to keep "polling" it continuously, until it sees the end
   * of it. So, to know the end of the request, its known that it must finish with specific
   * characters. But what if it doesn't have them? That's why this application will have two conditions
   * to finish the parser, which are time and space. I'll pick the space to be configured by the developers
   *
   */
  class Parser {

  public:

    enum class State {
      Begin,
      Method, // Looking for method string
      Path, // Looking for the route/path target
      ProtocolVersion,
      RequestLineLF,
      HeadersNameStart,
      HeadersName,
      HeadersValueStart,
      HeadersValue,
      HeadersValueLF,
      HeadersEndLF,
      FinishedWithError,
      Finished,
    };

    explicit Parser(uint32_t initial_size = DEFAULT_BUFFER_SIZE) {
      m_buffer.reserve(initial_size);
    }

    void Increment(char* buffer) noexcept {
      Increment(std::string_view(buffer));
    }

    /**
     *
     * @param buffer The buffer that contains the raw string to be parsed
     */
    void Increment(std::string_view buffer) noexcept;

    [[nodiscard]] State GetParserState() const {
      return m_internal_state;
    }

    [[nodiscard]] Util::Net::Methods GetParserMethodState() const {
      return m_request.m_request_method;
    }

    [[nodiscard]] std::string_view GetErrorReason() const {
      return m_error_reason;
    }

    [[nodiscard]] bool HasParserFinished() const {
      return m_internal_state == State::Finished || m_internal_state == State::FinishedWithError;
    }

  private:

    std::string m_buffer;
    State m_internal_state = State::Begin;
    Request m_request;
    HeaderPairSpan m_aux_pair; // auxiliar pair for iterating between the states
    std::size_t m_token_start = 0;
    std::size_t m_bytes_parsed = 0;
    std::string m_error_reason;

    void Parse(std::string_view buffer);
    void ValidateParser() noexcept;

  };




}
