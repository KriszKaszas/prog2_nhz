#pragma once

#include "Person.hpp"
#include "Vector.hpp"

class Client : public Person
{
public:
  enum class Type
  {
	INDIVIDUAL, COMPANY
  };

  enum class Status
  {
	ACTIVE, INACTIVE
  };

private:
  Type m_type;
  Status m_status;

  Vector<int> m_vehicles;

public:
  static Type typeFromString(const String& type) noexcept(false);
  static Status statusFromString(const String& status) noexcept(false);

  static String typeToString(Type type) noexcept;
  static String statusToString(Status status) noexcept;

  Client(int key, const String& name, const String& phone, const String& email, Type type, Status status) noexcept;

  Client(const Client& other) noexcept = default;
  Client(Client&& other) noexcept = default;

  ~Client() noexcept = default;

  Client& operator=(const Client& other) noexcept = default;
  Client& operator=(Client&& other) noexcept = default;

  Type& type() noexcept;
  const Type& type() const noexcept;

  Status& status() noexcept;
  const Status& status() const noexcept;

  Vector<int>& vehicles() noexcept;
  const Vector<int>& vehicles() const noexcept;
};
