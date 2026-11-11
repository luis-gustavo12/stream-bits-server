#include "net/http.hpp"

#include <iostream>

void StreamBits::Http::Parser::Increment(const std::string_view buffer) noexcept {

  std::size_t max = buffer.length();

  if (m_internal_state == Begin)
    m_internal_state = Method;

  for (std::size_t idx = 0; idx < max; idx++, m_bytes_parsed++) {

    const char c = buffer[idx];

    switch (m_internal_state) {

    case Begin:

      m_internal_state = Method;
      m_token_start = idx;

      break;

    case Method: {
      if (c == ' ') {

        const std::size_t method_length = idx - m_token_start;
        const std::string_view method_view = buffer.substr(m_token_start, method_length);

        if (method_view == "GET")
          m_request.m_request_method = Methods::Get;
        else if (method_view == "POST")
          m_request.m_request_method = Methods::Post;
        else if (method_view == "DELETE")
          m_request.m_request_method = Methods::Delete;
        else if (method_view == "UPDATE")
          m_request.m_request_method = Methods::Update;
        else if (method_view == "READ")
          m_request.m_request_method = Methods::Read;

        else {
          std::cout << "No valid method found!!!!\n";
          m_internal_state = FinishedWithError;
          return;
        }

        m_internal_state = Path;
        m_token_start = idx + 1;

      }

      else if ( (c >= 'A' && c <= 'Z') && m_bytes_parsed >= 6) {
        std::cout << "Invalid structure detected!!";
        m_internal_state = FinishedWithError;
        return;
      }

      else if (m_bytes_parsed > 9) {
        m_internal_state = FinishedWithError;
        return;
      }

      break;

    }

    case Path:
      return;
      break;

    case FinishedWithError:
      return;

    case Finished:
      return;
      break;
    default:
      return;
    }



  }



}
