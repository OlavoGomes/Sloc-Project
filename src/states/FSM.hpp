#ifndef FSM_HPP
#define FSM_HPP
#include <cstddef>
#include <cstdint>

enum state_e {
  CODE,
  STRING,
  STRING_NL,
  RAW_STRING,
  STATE_SLASH,
  STATE_SLASH_SLASH,
  LINE_COMMENT,
  LINE_DOXY,
  STATE_SLASH_STAR,
  COMMENT_BLOCK,
  DOXY_BLOCK,
  R_STATE,
  SLASH_STATE,
  STAR_STATE,
  QUOTE_STATE,
  PARENTHESES_STATE,
};

enum input_e {
  QUOTES,         // -> "
  R_SLASH,        // -> / ;
  L_SLASH,        // -> \ ;
  STAR,           // -> *
  EXCLAMATION,    // -> !
  CHAR_R,         // -> R
  NEWLINE,        // -> \n
  SPACE,          // -> spaces and tabs
  O_PARENTHESES,  // -> (
  C_PARENTHESES,  // -> )
  UNDEFINED,      // everything else

};

class FSM {
  state_e m_state{ CODE };
  input_e m_input{ UNDEFINED };
  bool m_comment{ false };
  bool m_blanck{ true };
  bool m_doxy{ false };
  bool m_codes{ false };

  bool m_in_doxy_block = false;
  bool m_in_doxy_line = false;

  std::size_t q_comment{ 0 };
  std::size_t q_blank{ 0 };
  std::size_t q_doxy{ 0 };
  std::size_t q_codes{ 0 };
  std::size_t q_lines{ 0 };

  bool first{ true };

public:
  FSM() = default;
  /*!
   * returns the total of blanck lines in the file
   */
  std::size_t get_blanck() const { return q_blank; }
  /*!
   * returns the total of normal comments in the file
   */
  std::size_t get_comments() const { return q_comment; }
  /*!
   * returns the total of doxygen comments in the file
   */
  std::size_t get_doxyC() const { return q_doxy; }
  /*!
   * returns the total of lines in the file
   */
  std::size_t get_lines() const { return q_lines; }
  /*!
   * returns the total of code lines in the file
   */
  std::size_t get_codes() const { return q_codes; }

  /*!
   * Says what type of input the character is.
   *
   * @param character one character of the line
   */
  void process_events(char character);
  /*!
   * Update the state according the m_input.
   */
  void update();
  /*!
   * verify whats heppend in the line, checking if it had comments, code or doxygen code and adds it
   * to the total
   */
  void render();
};

#endif
