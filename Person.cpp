#include "Person.hpp"

Person::Person(int key, const String& name, const String& phone, const String& email) noexcept
  : m_key(key), m_name(name), m_phone(phone), m_email(email)
{
}

int Person::key() const noexcept
{
  return m_key;
}

String& Person::name() noexcept
{
  return m_name;
}

const String& Person::name() const noexcept
{
  return m_name;
}

String& Person::phone() noexcept
{
  return m_phone;
}

const String& Person::phone() const noexcept
{
  return m_phone;
}

String& Person::email() noexcept
{
  return m_email;
}

const String& Person::email() const noexcept
{
  return m_email;
}
