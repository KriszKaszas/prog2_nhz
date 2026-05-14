#include "String.hpp"

#include <sstream>

void String::reset() noexcept
{
  if (m_cstr != nullptr)
  {
    delete[] m_cstr;
    m_cstr = nullptr;
  }
}

String::String() noexcept
  : m_cstr(nullptr), m_size(0), m_capacity(32)
{
  m_cstr = new char[m_capacity];
  m_cstr[0] = '\0';
}

String::String(const char* cstr) noexcept
  : m_cstr(nullptr), m_size(std::strlen(cstr)), m_capacity(std::strlen(cstr) + 1)
{
  m_cstr = new char[m_capacity];
  std::strcpy(m_cstr, cstr);
}

String::String(const String& other) noexcept
  : m_cstr(nullptr), m_size(other.m_size), m_capacity(other.m_capacity)
{
  m_cstr = new char[m_capacity];
  std::strcpy(m_cstr, other.m_cstr);
}

String::String(String&& other) noexcept
  : m_cstr(other.m_cstr), m_size(other.m_size), m_capacity(other.m_capacity)
{
  other.reset();
}

String::~String() noexcept
{
  reset();
}

String& String::operator=(const String& other) noexcept
{
  reset();

  m_size = other.m_size;
  m_capacity = other.m_capacity;
  m_cstr = new char[m_capacity];

  std::strcpy(m_cstr, other.m_cstr);

  return *this;
}

String& String::operator=(String&& other) noexcept
{
  reset();

  m_size = other.m_size;
  m_capacity = other.m_capacity;
  m_cstr = other.m_cstr;

  other.m_cstr = nullptr;

  return *this;
}

String& String::operator=(const char* cstr) noexcept
{
  reset();

  m_size = std::strlen(cstr);
  m_capacity = m_size + 1;
  m_cstr = new char[m_capacity];

  std::strcpy(m_cstr, cstr);

  return *this;
}

bool String::operator==(const String& other) const noexcept
{
    return std::strcmp(m_cstr, other.m_cstr) == 0;
}

bool String::operator!=(const String& other) const noexcept
{
  return std::strcmp(m_cstr, other.m_cstr) != 0;
}

bool String::operator==(const char* cstr) const noexcept
{
  return std::strcmp(m_cstr, cstr) == 0;
}

bool String::operator!=(const char* cstr) const noexcept
{
  return std::strcmp(m_cstr, cstr) != 0;
}

const char* String::c_str() const noexcept
{
  return m_cstr;
}

std::istream& operator>>(std::istream& is, String& str) noexcept(false)
{
  for (int ch = is.peek(); std::isspace(ch); is.get(), ch = is.peek());

  std::stringstream ss;

  for (int ch = is.peek(); !is.eof() && !std::isspace(ch); ss.put(static_cast<char>(is.get())), ch = is.peek());

  str = ss.str().c_str();

  return is;
}

std::ostream& operator<<(std::ostream& os, const String& str) noexcept(false)
{
  return os << str.c_str();
}
