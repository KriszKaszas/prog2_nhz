#pragma once

#include "String.hpp"

class Person
{
private:
  int m_key;

  String m_name;
  String m_phone;
  String m_email;
  
public:
  Person(int key, const String& name, const String& phone, const String& email) noexcept;
  Person(const Person& other) noexcept = default;
  Person(Person&& other) noexcept = default;

  virtual ~Person() noexcept = default;

  Person& operator=(const Person& other) noexcept = default;
  Person& operator=(Person&& other) noexcept = default;

  int key() const noexcept;

  String& name() noexcept;
  const String& name() const noexcept;

  String& phone() noexcept;
  const String& phone() const noexcept;

  String& email() noexcept;
  const String& email() const noexcept;
};
