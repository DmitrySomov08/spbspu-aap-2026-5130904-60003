#include <cstddef>
#include <cstring>
#include <iostream>
#include <memory>
#include <new>

namespace kovalenko {
  const int memory_error_code = 1;
  const int input_error_code = 2;

  const std::size_t symbols_count = 256;
  const std::size_t top_count = 3;

  static char* copyCommonSymbols(char* result, const char* first, const char* second)
  {
    std::size_t length = 0;
    for (std::size_t i = 0; first[i] != '\0'; ++i) {
      if (std::strchr(second, first[i]) != nullptr) {
        result[length] = first[i];
        ++length;
      }
    }
    result[length] = '\0';
    return result;
  }

  static std::size_t findMostFrequent(const std::size_t* counts)
  {
    std::size_t best = 0;
    for (std::size_t symbol = 1; symbol < symbols_count; ++symbol) {
      if (counts[symbol] > counts[best]) {
        best = symbol;
      }
    }
    return best;
  }

  static char* copyTopFrequentSymbols(char* result, const char* source)
  {
    std::size_t counts[symbols_count] = {};
    for (std::size_t i = 0; source[i] != '\0'; ++i) {
      const unsigned char symbol = static_cast< unsigned char >(source[i]);
      if (symbol != ' ') {
        ++counts[symbol];
      }
    }

    bool is_top[symbols_count] = {};
    for (std::size_t i = 0; i < top_count; ++i) {
      const std::size_t best = findMostFrequent(counts);
      if (counts[best] > 0) {
        is_top[best] = true;
        counts[best] = 0;
      }
    }

    std::size_t length = 0;
    for (std::size_t symbol = 0; symbol < symbols_count; ++symbol) {
      if (is_top[symbol]) {
        result[length] = static_cast< char >(symbol);
        ++length;
      }
    }
    result[length] = '\0';
    return result;
  }

  static std::unique_ptr< char[] > readLine(std::istream& input)
  {
    std::size_t length = 0;
    std::unique_ptr< char[] > line(new char[length + 1]);
    line[0] = '\0';
    char symbol = '\0';
    while (input.get(symbol) && (symbol != '\n')) {
      std::unique_ptr< char[] > new_line(new char[length + 2]);
      for (std::size_t i = 0; i < length; ++i) {
        new_line[i] = line[i];
      }
      new_line[length] = symbol;
      new_line[length + 1] = '\0';
      line = std::move(new_line);
      ++length;
    }
    return line;
  }
}

int main()
{
  try {
    const std::unique_ptr< char[] > line = kovalenko::readLine(std::cin);
    if (std::cin.bad() || (std::cin.eof() && (line[0] == '\0'))) {
      std::cerr << "Error: cannot read input\n";
      return kovalenko::input_error_code;
    }

    const std::unique_ptr< char[] > common(new char[std::strlen(line.get()) + 1]);
    kovalenko::copyCommonSymbols(common.get(), line.get(), "abc ef");
    std::cout << common.get() << "\n";

    char top[kovalenko::top_count + 1] = {};
    kovalenko::copyTopFrequentSymbols(top, line.get());
    std::cout << top << "\n";
  } catch (const std::bad_alloc&) {
    std::cerr << "Error: not enough memory\n";
    return kovalenko::memory_error_code;
  }
  return 0;
}
