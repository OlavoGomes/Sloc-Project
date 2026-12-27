/*!
 * @file main.cpp
 * @description
 * This program implements a single line of code count for C/C++ programs.
 * @author	Add your name here
 * @date	September, 9th 2026.
 * @remark On 2022-09-9 changed ...
 */
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <dirent.h>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include "states/FSM.cpp"
#include <unordered_map>

namespace fs = std::filesystem;
//== Enumerations

/// This enumeration lists all the supported languages.
enum lang_type_e : std::uint8_t {
  C = 0,  //!< C language
  CPP,    //!< C++ language
  H,      //!< C/C++ header
  HPP,    //!< C++ header
  UNDEF,  //!< Undefined type.
};

//== Class/Struct declaration

/// Integer type for counting lines.
using count_t = unsigned long;
/// Stores the file information we are collecting.
class FileInfo {
public:
  std::string filename;      //!< the filename.
  lang_type_e type{ CPP };   //!< the language type.
  count_t n_blank{ 0 };      //!< # of blank lines in the file.
  count_t n_comments{ 0 };   //!< # of comment lines.
  count_t n_docblocks{ 0 };  //!< # of comment lines inside a doc block.
  count_t n_loc{ 0 };        //!< # lines of code.
  count_t n_lines{ 0 };      //!< # of lines.

  /// Ctro.
  FileInfo(std::string fn = "",
           lang_type_e t = UNDEF,
           count_t nb = 0,
           count_t nc = 0,
           count_t nl = 0,
           count_t ni = 0)
      : filename{ std::move(fn) }, type{ t }, n_blank{ nb }, n_comments{ nc }, n_loc{ nl },
        n_lines{ ni } {
    /* empty*/
  }

  std::string GetFileName() { return filename; }
};

/// The running options provided via CLI.
struct RunningOpt {
  std::vector<std::string> input_list;
  std::unordered_map<std::string, bool> init_options{
    { "r", false }, { "-S", false }, { "-s", false }, { "f", false }, { "c", false },
    { "t", false }, { "b", false },  { "d", false },  { "s", false }, { "a", false },
  };
};

//== Aux functions

// trim from left
inline std::string ltrim(const std::string& s, const char* t = " \t\n\r\f\v") {
  std::string clone{ s };
  clone.erase(0, clone.find_first_not_of(t));
  return clone;
}

// Help function
void usage(std::string Erro = "", std::string Warning = "") {
  if (Erro != "") {
    std::cerr << "\n" << "ERROR: " << std::quoted(Erro) << "\n\n";
  }
  if (Warning != "") {
    std::cerr << "\n" << "WARNING: " << std::quoted(Warning) << "\n\n";
  }
  if (Erro == "" and Warning == "") {
    std::cout << "Welcome to sloc, version 1.0, (c) DIMAp/UFRN.\n\n"
              << "Sloc is a program that counts type of lines in a C++ file\n\n";
  }
  std::cout << "USAGE:\n"
            << "sloc [-h | --help] [-r] [(-s | -S) f|t|c|b|d|s|a] <file | directory>\n\n"
            << "OPTIONS:\n"
            << "-h/--help:\n         Display this information.\n\n"
            << "-r:\n         Look for files recursively in the directory provided.\n\n"
            << "-s f|t|c|d|b|s|a\n         Sort table in ASCENDING order by (f)ilename, (t) "
               "filetype, (c)omments, (d)oc comments, (b)lank lines, (s)loc, or (a)ll. Default is "
               "to show files in ordem of appearance.\n\n"
            << "-S f|t|c|d|b|s|a\n         Sort table in DESCENDING order by (f)ilename, (t) "
               "filetype, (c)omments, (d)oc comments, (b)lank lines, (s)loc, or (a)ll. Default is "
               "to show files in ordem of appearance.\n";

  std::exit(EXIT_SUCCESS);
}

RunningOpt validate_arg(int argc, char* argv[]) {
  RunningOpt options;

  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      auto c = argv[i][1];
      if (c != 'h' and c != 'r' and c != 's' and c != 'S' and c != '-') {
        usage("Invalid command line argument.");
      }
      if (argv[i][1] == '-' and std::string(argv[i]) != "--help") {
        usage("Invalid command line argument.");
      }
      if (std::string(argv[i]) == "--help" or std::string(argv[i]) == "-h") {
        usage();
      }
      if (std::string(argv[i]) == "-r") {
        options.init_options.at("r") = true;
        continue;
      }

      if (std::string(argv[i]) == "-s" or std::string(argv[i]) == "-S") {
        options.init_options.at(std::string(argv[i])) = true;

        if (i + 1 < argc) {
          std::string choice = argv[i + 1];
          if (choice != "f" and choice != "s" and choice != "a" and choice != "t" and choice != "c"
              and choice != "d" and choice != "b") {
            usage("Invalid sorting field.");
          options.init_options.at(choice) = true;
          i++;
              }
        } else {
          usage("Missing sorting field after " + std::string(argv[i]));
        }
        continue;
      }
    } else {
      options.input_list.push_back(argv[i]);
    }
  }
  return options;
}

void get_file(std::string list, std::vector<FileInfo>& archives, bool recursive) {
  if (recursive) {
    for (auto const& dir_entry : fs::recursive_directory_iterator(list)) {
      if (dir_entry.path().extension() == ".cpp" or dir_entry.path().extension() == ".hpp"
          or dir_entry.path().extension() == ".h" or dir_entry.path().extension() == ".c"
          or dir_entry.path().extension() == ".CPP" or dir_entry.path().extension() == ".HPP"
          or dir_entry.path().extension() == ".H" or dir_entry.path().extension() == ".C"
          || dir_entry.path().extension() == ".c") {
        FileInfo temp{ dir_entry.path() };
        archives.push_back(temp);
      } else {
        continue;
      }
    }
  } else {
    for (auto const& dir_entry : fs::directory_iterator(list)) {
      if (dir_entry.path().extension() == ".cpp" or dir_entry.path().extension() == ".hpp"
          or dir_entry.path().extension() == ".h" or dir_entry.path().extension() == ".c"
          or dir_entry.path().extension() == ".CPP" or dir_entry.path().extension() == ".HPP"
          or dir_entry.path().extension() == ".H" or dir_entry.path().extension() == ".C"
          || dir_entry.path().extension() == ".c") {
        FileInfo temp{ dir_entry.path() };
        archives.push_back(temp);
      } else {
        continue;
      }
    }
  }
}

FileInfo FileScan(FileInfo file) {
  std::string name = file.GetFileName();
  std::ifstream Files(name);
  fs::path pth(name);
  if (!Files.is_open()) {
    usage(("Sorry, unable to read " + name));
  }
  FSM fl;
  std::string line;
  while (std::getline(Files, line)) {
    for (size_t i{ 0 }; i < line.size(); i++) {
      fl.process_events(line[i]);
      fl.update();
    }
    fl.process_events('\n');
    fl.update();
  }
  FileInfo temp;
  temp.filename = file.filename;
  if (pth.extension() == ".cpp" || pth.extension() == ".CPP") {
    temp.type = CPP;
  } else if (pth.extension() == ".hpp" || pth.extension() == ".HPP") {
    temp.type = HPP;
  } else if (pth.extension() == ".c" || pth.extension() == ".C") {
    temp.type = C;
  } else if (pth.extension() == ".h" || pth.extension() == ".H") {
    temp.type = H;
  } else {
    temp.type = UNDEF;
  }
  temp.n_blank = fl.get_blanck();
  temp.n_comments = fl.get_comments();
  temp.n_loc = fl.get_codes();
  temp.n_docblocks = fl.get_doxyC();
  temp.n_lines = fl.get_lines();

  return temp;
}

char sort_option = ' ';

bool asc(const FileInfo& file_a, const FileInfo& file_b) {
  if (sort_option == 'f') {
    return file_a.filename < file_b.filename;
  } else if (sort_option == 't') {
    return file_a.type < file_b.type;
  } else if (sort_option == 'c') {
    return file_a.n_comments < file_b.n_comments;
  } else if (sort_option == 'd') {
    return file_a.n_docblocks < file_b.n_docblocks;
  } else if (sort_option == 'b') {
    return file_a.n_blank < file_b.n_blank;
  } else if (sort_option == 's') {
    return file_a.n_loc < file_b.n_loc;
  } else if (sort_option == 'a') {
    return file_a.n_lines < file_b.n_lines;
  }

  return false;
}

bool desc(const FileInfo& file_a, const FileInfo& file_b) { return asc(file_b, file_a); }

std::string format_column(count_t value, count_t total) {
  std::stringstream stream;

  if (total == 0) {
    stream << value << " (0.0%)";
    return stream.str();
  }

  stream << value << " (" << std::fixed << std::setprecision(1) << (100.0 * value / total) << "%)";
  return stream.str();
}

std::string build_row(size_t filename_width,
                      std::string filename_str,
                      std::string type_str,
                      std::string comments_str,
                      std::string doxy_str,
                      std::string blank_str,
                      std::string codes_str,
                      std::string lines_str) {
  std::stringstream stream;
  stream << std::left;

  stream << std::setw(filename_width) << filename_str;
  stream << " " << std::setw(15) << type_str;
  stream << " " << std::setw(12) << comments_str;
  stream << " " << std::setw(12) << doxy_str;
  stream << " " << std::setw(12) << blank_str;
  stream << " " << std::setw(12) << codes_str;
  stream << " " << std::setw(8) << lines_str;

  return stream.str();
}

std::string get_type(lang_type_e type) {
  if (type == C) {
    return "C";
  } else if (type == CPP) {
    return "C++";
  } else if (type == H) {
    return "C/C++ header";
  } else if (type == HPP) {
    return "C++ header";
  } else {
    return "Undefined";
  }
}

void SortedOutput(RunningOpt options, std::vector<FileInfo>& archives) {
  for (size_t i = 0; i < archives.size(); i++) {
    archives[i] = FileScan(archives[i]);
  }

  if (options.init_options.at("f")) {
    sort_option = 'f';
  } else if (options.init_options.at("t")) {
    sort_option = 't';
  } else if (options.init_options.at("c")) {
    sort_option = 'c';
  } else if (options.init_options.at("d")) {
    sort_option = 'd';
  } else if (options.init_options.at("b")) {
    sort_option = 'b';
  } else if (options.init_options.at("s")) {
    sort_option = 's';
  } else if (options.init_options.at("a")) {
    sort_option = 'a';
  }

  if (options.init_options.at("-s")) {
    std::stable_sort(archives.begin(), archives.end(), asc);
  } else if (options.init_options.at("-S")) {
    std::stable_sort(archives.begin(), archives.end(), desc);
  }

  size_t filename_width = std::string("Filename").size();
  for (size_t i = 0; i < archives.size(); i++) {
    if (archives[i].filename.size() > filename_width) {
      filename_width = archives[i].filename.size();
    }
  }

  std::cout << "Files processed: " << archives.size() << "\n";

  std::string header_row = build_row(filename_width,
                                     "Filename",
                                     "Language",
                                     "Comments",
                                     "Doc Comments",
                                     "Blank",
                                     "Code",
                                     "# of lines");
  std::string separator(header_row.size(), '-');

  std::cout << separator << "\n";
  std::cout << header_row << "\n";
  std::cout << separator << "\n";

  count_t sum_comments = 0;
  count_t sum_doxy = 0;
  count_t sum_blank = 0;
  count_t sum_codes = 0;
  count_t sum_lines = 0;

  for (size_t i = 0; i < archives.size(); i++) {
    sum_comments += archives[i].n_comments;
    sum_doxy += archives[i].n_docblocks;
    sum_blank += archives[i].n_blank;
    sum_codes += archives[i].n_loc;
    sum_lines += archives[i].n_lines;

    std::string current_row = build_row(filename_width,
                                        archives[i].filename,
                                        get_type(archives[i].type),
                                        format_column(archives[i].n_comments, archives[i].n_lines),
                                        format_column(archives[i].n_docblocks, archives[i].n_lines),
                                        format_column(archives[i].n_blank, archives[i].n_lines),
                                        format_column(archives[i].n_loc, archives[i].n_lines),
                                        std::to_string(archives[i].n_lines));
    std::cout << current_row << "\n";
  }

  std::cout << separator << "\n";

  if (archives.size() > 1) {
    std::string footer_row = build_row(filename_width,
                                       "SUM",
                                       "",
                                       std::to_string(sum_comments),
                                       std::to_string(sum_doxy),
                                       std::to_string(sum_blank),
                                       std::to_string(sum_codes),
                                       std::to_string(sum_lines));

    std::cout << footer_row << "\n";
    std::cout << separator << "\n";
  }
}

//== Main entry

int main(int argc, char* argv[]) {
  RunningOpt options;
  if (argc == 1) {
    usage();
  }
  options = validate_arg(argc, argv);

  std::vector<FileInfo> archives;

  for (size_t i = 0; i < options.input_list.size(); i++) {
    fs::path a{ options.input_list[i] };

    if (!fs::exists(a)) {
      std::cerr << "Sorry, unable to read \"" << options.input_list[i] << "\".\n";
      continue;
    }

    if (fs::is_directory(a)) {
      size_t size_before = archives.size();

      get_file(options.input_list[i], archives, options.init_options.at("r"));

      if (archives.size() == size_before) {
        std::cerr << "Sorry, unable to find any supported source file inside directory \""
                  << options.input_list[i] << "\".\n";
        continue;
      }
    } else {
      std::string ext = a.extension().string();
      if (ext == ".cpp" or ext == ".hpp" or ext == ".h" or ext == ".c" or ext == ".CPP"
          or ext == ".HPP" or ext == ".H" or ext == ".C") {
        FileInfo temp{ options.input_list[i] };
        archives.push_back(temp);
      } else {
        std::cerr << "Sorry, \"" << ext << "\" files are not supported at this time.\n";
        continue;
      }
    }
  }

  if (!archives.empty()) {
    SortedOutput(options, archives);
  }

  return EXIT_SUCCESS;
}
