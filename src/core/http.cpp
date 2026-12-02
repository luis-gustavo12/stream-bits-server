#include "../../include/core/http.hpp"

#include <cctype>
#include <iostream>

static constexpr bool IsEndOfLine(const char c) {
  return c == '\r' || c == '\n';
}

void StreamBits::Http::Parser::Increment(const std::string_view buffer) noexcept {


  m_buffer.append(buffer); // copy necessary here

  Parse(buffer);

  m_request.Print(buffer);

}

void StreamBits::Http::Parser::Parse(const std::string_view buffer) {

  const std::size_t max = buffer.length();

  if (m_internal_state == State::Begin)
    m_internal_state = State::Method;

  for (std::size_t idx = 0; idx < max; idx++, m_bytes_parsed++) {

    const char c = buffer[idx];

    switch (m_internal_state) {

    case State::Begin:

      m_internal_state = State::Method;
      m_token_start = idx;

      break;

    case State::Method: {

      // RFC 9112 §2.2: ignore empty lines before the request-line
      if (idx == m_token_start && IsEndOfLine(c)) {
        m_token_start = idx + 1;
        break;
      }

      if (c == ' ') {

        const std::size_t method_length = idx - m_token_start;

        if (method_length == 0) {
          m_internal_state = State::FinishedWithError;
          return;
        }

        const std::string_view method_view = buffer.substr(m_token_start, method_length);

        using Util::Net::Methods;

        if (method_view == "GET")
          m_request.m_request_method = Methods::Get;
        else if (method_view == "POST")
          m_request.m_request_method = Methods::Post;
        else if (method_view == "PUT")
          m_request.m_request_method = Methods::Put;
        else if (method_view == "PATCH")
          m_request.m_request_method = Methods::Patch;
        else if (method_view == "DELETE")
          m_request.m_request_method = Methods::Delete;
        else if (method_view == "HEAD")
          m_request.m_request_method = Methods::Head;
        else if (method_view == "OPTIONS")
          m_request.m_request_method = Methods::Options;

        else {
          std::cout << "No valid method found!!!!\n";
          m_request.m_request_method = Methods::Unknown;
        }

        m_internal_state = State::Path;
        m_token_start = idx + 1;

      }

      else if (!std::isupper(static_cast<unsigned char>(c))) {
        m_error_reason = "Invalid char found!!\n";
        m_internal_state = State::FinishedWithError;
        return;
      }

      else if (m_bytes_parsed >= 7) {
        m_error_reason = "Invalid structure detected!!";
        m_internal_state = State::FinishedWithError;
        return;
      }

      else if (m_bytes_parsed > 9) {
        m_internal_state = State::FinishedWithError;
        return;
      }

      break;

    }

    case State::Path: {

      if (c == ' ') {
        const auto path_length = idx - m_token_start;
        const std::string_view path = buffer.substr(m_token_start, path_length);
        m_request.m_target_path = path;
        m_token_start = idx + 1;
        m_internal_state = State::ProtocolVersion;
      }
      break;
    }

    case State::ProtocolVersion: {

      if (c == '\r') {
        m_request.m_protocol_version = buffer.substr(m_token_start, idx - m_token_start);
        m_internal_state = State::RequestLineLF;
      }

      break;
    }

    case State::RequestLineLF:

      if (c != '\n') {
        m_internal_state = State::FinishedWithError;
        return;
      }

      m_internal_state = State::HeadersNameStart;
      break;


    case State::HeadersNameStart: {

      if (c == '\r') {
        m_internal_state = State::HeadersEndLF;
        break;
      }

      m_internal_state = State::HeadersName;
      m_aux_pair.name_offset = idx;
      break;
    }

    case State::HeadersName: {

      if (c == ':') {
        m_aux_pair.name_length = idx - m_aux_pair.name_offset;
        m_aux_pair.value_offset = idx + 1;
        m_internal_state = State::HeadersValueStart;
        break;
      }

      break;
    }

    case State::HeadersValueStart: {
      if (! (c == ' ' || c == '\t')) { // if not equal space or '\t'
        m_aux_pair.value_offset = idx;
        m_internal_state = State::HeadersValue;
      }
      break;
    }

    case State::HeadersValue: {

      if (c == '\r') {
        m_aux_pair.value_length = idx - m_aux_pair.value_offset;
        m_internal_state = State::HeadersValueLF;
      }

      break;
    }

    case State::HeadersValueLF: {
      if (c == '\n') {
        m_request.headers[m_request.headers_count++] = m_aux_pair;
        m_aux_pair.Clear();
        m_internal_state = State::HeadersNameStart;
      }
      break;
    }

    case State::HeadersEndLF: {
      m_internal_state = State::Finished;
      break;
    }

    case State::FinishedWithError:
      return;

    case State::Finished:

      ValidateParser();

      return;
    default:
      return;
    }



  }

  std::cout << "Hello!\n";

}

void StreamBits::Http::Parser::ValidateParser() noexcept {

}
