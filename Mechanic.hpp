#pragma once

#include "Person.hpp"
#include "String.hpp"

class Mechanic : public Person
{
private:
  String m_role;

public:
  Mechanic(int key, const String& name, const String& phone, const String& email, const String& role) noexcept;
  Mechanic(const Mechanic&) noexcept = default;
  Mechanic(Mechanic&&) noexcept = default;

  ~Mechanic() noexcept = default;
  
  Mechanic& operator=(const Mechanic&) noexcept = default;
  Mechanic& operator=(Mechanic&&) noexcept = default;
  
  String& role() noexcept;
  const String& role() const noexcept;
};
