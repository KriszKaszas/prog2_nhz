#pragma once

#include <utility>
#include <cstring>
#include <iostream>
#include <cctype>

class String
{
private:
  char* m_cstr;
  size_t m_size;
  size_t m_capacity;

  void reset() noexcept;

public:
  String() noexcept;
  explicit String(const char* cstr) noexcept;

  String(const String& other) noexcept;
  String(String&& other) noexcept;

  ~String() noexcept;

  String& operator=(const String& other) noexcept;
  String& operator=(String&& other) noexcept;
  String& operator=(const char* cstr) noexcept;

  bool operator==(const String& other) const noexcept;
  bool operator!=(const String& other) const noexcept;
  bool operator==(const char* cstr) const noexcept;
  bool operator!=(const char* cstr) const noexcept;

  const char* c_str() const noexcept;
};

std::istream& operator>>(std::istream& is, String& str) noexcept(false);
std::ostream& operator<<(std::ostream& os, const String& str) noexcept(false);
