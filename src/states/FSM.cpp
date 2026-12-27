#include "FSM.hpp"

#ifndef FSM_CPP
# define FSM_CPP

void FSM::process_events(char charachter) {
  if (charachter == '"') {
    m_input = QUOTES;
  } else if (charachter == '/') {
    m_input = R_SLASH;
  } else if (charachter == '\\') {
    m_input = L_SLASH;
  } else if (charachter == '*') {
    m_input = STAR;
  } else if (charachter == '!') {
    m_input = EXCLAMATION;
  } else if (charachter == 'R') {
    m_input = CHAR_R;
  } else if (charachter == '(') {
    m_input = O_PARENTHESES;
  } else if (charachter == ')') {
    m_input = C_PARENTHESES;
  } else if (charachter == '\n') {
    m_input = NEWLINE;
  } else {
    if (charachter == ' ' || charachter == '\t' || charachter == '\r') {
      m_input = SPACE;
    } else {
      m_input = UNDEFINED;
    }
  }
}

void FSM::update() {

  if (m_state == CODE) {
    if (m_input == QUOTES) {
      m_state = STRING;
      m_codes = true;
    } else if (m_input == R_SLASH) {
      m_state = STATE_SLASH;
    } else if (m_input == CHAR_R) {
      m_state = R_STATE;
      m_codes = true;
    } else if (m_input == NEWLINE) {
      render();
    } else if (m_input != SPACE) {
      m_codes = true;
    }
  }

  else if (m_state == STRING) {
    if (m_input == QUOTES) {
      m_state = CODE;
      m_codes = true;
    } else if (m_input == L_SLASH) {
      m_state = STRING_NL;
      m_codes = true;
    } else if (m_input == NEWLINE) {
      render();
      m_state = CODE;
    } else if (m_input != SPACE) {
      m_codes = true;
    }
  }

  else if (m_state == STRING_NL) {
    if (m_input == NEWLINE) {
      render();
      m_state = STRING;
    } else {
      m_codes = true;
      m_state = STRING;
    }
  }

  else if (m_state == R_STATE) {
    if (m_input == QUOTES) {
      m_state = QUOTE_STATE;
    } else if (m_input == R_SLASH) {
      m_state = STATE_SLASH;
    } else if (m_input == NEWLINE) {
      render();
      m_state = CODE;
    } else if (m_input != CHAR_R) {
      m_state = CODE;
    }
  }

  else if (m_state == QUOTE_STATE) {
    if (m_input == O_PARENTHESES) {
      m_state = RAW_STRING;
    } else if (m_input == QUOTES) {
      m_state = CODE;
    } else if (m_input == L_SLASH) {
      m_state = STRING_NL;
    } else if (m_input == NEWLINE) {
      render();
      m_state = CODE;
    } else {
      m_state = STRING;
    }
  }

  else if (m_state == RAW_STRING) {
    if (m_input == C_PARENTHESES) {
      m_state = PARENTHESES_STATE;
      m_codes = true;
    } else if (m_input == NEWLINE) {
      render();
    } else {
      m_codes = true;
    }
  }

  else if (m_state == PARENTHESES_STATE) {
    if (m_input == QUOTES) {
      m_state = CODE;
      m_codes = true;
    } else if (m_input == C_PARENTHESES) {
      m_state = PARENTHESES_STATE;
      m_codes = true;
    } else if (m_input == NEWLINE) {
      m_state = RAW_STRING;
      render();
    } else {
      m_state = RAW_STRING;
      m_codes = true;
    }
  }

  else if (m_state == STATE_SLASH) {
    if (m_input == R_SLASH) {
      m_state = STATE_SLASH_SLASH;
    } else if (m_input == STAR) {
      m_state = STATE_SLASH_STAR;
    } else {
      m_codes = true;
      if (m_input == QUOTES) {
        m_state = STRING;
      } else if (m_input == CHAR_R) {
        m_state = R_STATE;
      } else if (m_input == NEWLINE) {
        m_state = CODE;
        render();
      } else {
        m_state = CODE;
      }
    }
  }

  else if (m_state == STATE_SLASH_SLASH) {
    if (m_input == R_SLASH || m_input == EXCLAMATION) {
      m_state = LINE_DOXY;
      m_doxy = true;
      m_in_doxy_line = true;
    } else if (m_input == NEWLINE) {
      m_comment = true;
      m_state = CODE;
      render();
    } else if (m_input == L_SLASH) {
      m_comment = true;
      m_in_doxy_line = false;
      m_state = SLASH_STATE;
    } else {
      m_state = LINE_COMMENT;
      m_comment = true;
      m_in_doxy_line = false;
    }
  }

  else if (m_state == LINE_DOXY) {
    if (m_input == L_SLASH) {
      m_state = SLASH_STATE;
    } else if (m_input == NEWLINE) {
      m_doxy = true;
      m_state = CODE;
      render();
    }
  }

  else if (m_state == LINE_COMMENT) {
    if (m_input == L_SLASH) {
      m_state = SLASH_STATE;
    } else if (m_input == NEWLINE) {
      m_comment = true;
      m_state = CODE;
      render();
    }
  }

  else if (m_state == SLASH_STATE) {
    if (m_input == NEWLINE) {
      render();
      if (m_in_doxy_line) {
        m_state = LINE_DOXY;
        m_doxy = true;
      } else {
        m_state = LINE_COMMENT;
        m_comment = true;
      }
    } else if (m_input != L_SLASH) {
      if (m_in_doxy_line) {
        m_state = LINE_DOXY;
      } else {
        m_state = LINE_COMMENT;
      }
    }
  }

  else if (m_state == STATE_SLASH_STAR) {
    if (m_input == STAR || m_input == EXCLAMATION) {
      m_in_doxy_block = true;
      m_doxy = true;
      if (m_input == STAR) {
        m_state = STAR_STATE;
      } else {
        m_state = DOXY_BLOCK;
      }
    } else {
      m_in_doxy_block = false;
      m_comment = true;
      m_state = COMMENT_BLOCK;
      if (m_input == NEWLINE) {
        render();
      }
    }
  }

  else if (m_state == DOXY_BLOCK) {
    if (m_input == STAR) {
      m_state = STAR_STATE;
    } else if (m_input == NEWLINE) {
      render();
    }
  }

  else if (m_state == COMMENT_BLOCK) {
    if (m_input == STAR) {
      m_state = STAR_STATE;
    } else if (m_input == NEWLINE) {
      render();
    }
  }

  else if (m_state == STAR_STATE) {
    if (m_input == R_SLASH) {
      if (m_in_doxy_block)
        m_doxy = true;
      else
        m_comment = true;
      m_state = CODE;
    } else if (m_input == STAR) {
      m_state = STAR_STATE;
    } else if (m_input == NEWLINE) {
      if (m_in_doxy_block) {
        m_state = DOXY_BLOCK;
      } else {
        m_state = COMMENT_BLOCK;
      }
      render();
    } else {
      if (m_in_doxy_block) {
        m_state = DOXY_BLOCK;
      } else {
        m_state = COMMENT_BLOCK;
      }
    }
  }
}

void FSM::render() {
  if (m_state == COMMENT_BLOCK || (m_state == STAR_STATE && !m_in_doxy_block)) {
    m_comment = true;
  }

  if (m_state == DOXY_BLOCK || (m_state == STAR_STATE && m_in_doxy_block)) {
    m_doxy = true;
  }

  if (m_state == RAW_STRING || m_state == STRING) {
    m_codes = true;
  }

  q_lines++;

  if (m_codes) {
    q_codes++;
  }

  if (m_comment) {
    q_comment++;
  }

  if (m_doxy) {
    q_doxy++;
  }

  if (!m_codes && !m_comment && !m_doxy) {
    q_blank++;
  }

  m_codes = false;
  m_comment = false;
  m_doxy = false;
}

#endif
