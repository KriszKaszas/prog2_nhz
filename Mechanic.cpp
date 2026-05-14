#include "Mechanic.hpp"

Mechanic::Mechanic(int key, const String& name, const String& phone, const String& email, const String& role) noexcept
  : Person(key, name, phone, email), m_role(role)
{
}

String& Mechanic::role() noexcept
{
  return m_role;
}

const String& Mechanic::role() const noexcept
{
  return m_role;
}
