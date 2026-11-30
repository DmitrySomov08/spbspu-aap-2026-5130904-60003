#include <cctype>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <new>

namespace erarslan {

  std::size_t const kInitialCapacity = 16;
  std::size_t const kAlphabetSize = 26;
  std::size_t const kLatTwoBufferSize = kAlphabetSize + 1;
  char const* const kSecondString = "def ghk";

  char* readLine(std::istream& input)
  {
    std::size_t capacity = kInitialCapacity;
    std::size_t size = 0;
    char* buffer = new (std::nothrow) char[capacity];
    if (buffer == nullptr) {
      return nullptr;
    }

    char symbol = '\0';
    input >> std::noskipws;
    while (input >> symbol && symbol != '\n') {
      if (size + 1 == capacity) {
        std::size_t const newCapacity = capacity * 2;
        char* const new_buffer = new (std::nothrow) char[newCapacity];
        if (new_buffer == nullptr) {
          delete[] buffer;
          return nullptr;
        }
        for (std::size_t i = 0; i < size; ++i) {
          new_buffer[i] = buffer[i];
        }
        delete[] buffer;
        buffer = new_buffer;
        capacity = newCapacity;
      }
      buffer[size] = symbol;
      ++size;
    }
    buffer[size] = '\0';
    return buffer;
  }

  char* removeLatinLetters(char const* source, char* destination)
  {
    std::size_t j = 0;
    for (std::size_t i = 0; source[i] != '\0'; ++i) {
      unsigned char const symbol = static_cast< unsigned char >(source[i]);
      if (!std::isalpha(symbol)) {
        destination[j] = source[i];
        ++j;
      }
    }
    destination[j] = '\0';
    return destination;
  }

  void markLatinLetters(char const* text, int* seen)
  {
    for (std::size_t i = 0; text[i] != '\0'; ++i) {
      unsigned char const symbol = static_cast< unsigned char >(text[i]);
      if (std::isalpha(symbol)) {
        seen[std::tolower(symbol) - 'a'] = 1;
      }
    }
  }

  char* uniteLatinLetters(char const* first, char const* second, char* destination)
  {
    int seen[kAlphabetSize] = {};
    markLatinLetters(first, seen);
    markLatinLetters(second, seen);

    std::size_t j = 0;
    for (std::size_t k = 0; k < kAlphabetSize; ++k) {
      if (seen[k] != 0) {
        destination[j] = static_cast< char >('a' + k);
        ++j;
      }
    }
    destination[j] = '\0';
    return destination;
  }

  int run()
  {
    char* const input = readLine(std::cin);
    if (input == nullptr) {
      std::cerr << "Error: cannot allocate memory for the input string\n";
      return 1;
    }
    if (input[0] == '\0' && std::cin.eof()) {
      delete[] input;
      std::cerr << "Error: no input string\n";
      return 1;
    }

    std::size_t const length = std::strlen(input);
    char* const without_latin = new (std::nothrow) char[length + 1];
    char* const latin_letters = new (std::nothrow) char[kLatTwoBufferSize];
    if (without_latin == nullptr || latin_letters == nullptr) {
      delete[] without_latin;
      delete[] latin_letters;
      delete[] input;
      std::cerr << "Error: cannot allocate memory for the result\n";
      return 1;
    }

    std::cout << removeLatinLetters(input, without_latin) << '\n';
    std::cout << uniteLatinLetters(input, kSecondString, latin_letters) << '\n';

    delete[] without_latin;
    delete[] latin_letters;
    delete[] input;
    return 0;
  }

}

int main()
{
  return erarslan::run();
}
