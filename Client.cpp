#include "Client.hpp"

Client::Type Client::typeFromString(const String& type) noexcept(false)
{
  if (type == "INDIVIDUAL") return Type::INDIVIDUAL;
  if (type == "COMPANY")	return Type::COMPANY;
  
  throw std::invalid_argument("Invalid type string.");
}

Client::Status Client::statusFromString(const String& status) noexcept(false)
{
  if (status == "ACTIVE")   return Status::ACTIVE;
  if (status == "INACTIVE") return Status::INACTIVE;

  throw std::invalid_argument("Invalid status string.");
}

String Client::typeToString(Type type) noexcept
{
  switch (type)
  {
  case Type::INDIVIDUAL: return String("INDIVIDUAL");
  case Type::COMPANY:    return String("COMPANY");
  }

  return String();
}

String Client::statusToString(Status status) noexcept
{
  switch (status)
  {
  case Status::ACTIVE:   return String("ACTIVE");
  case Status::INACTIVE: return String("INACTIVE");
  }

  return String();
}

Client::Client(int key, const String& name, const String& phone, const String& email, Type type, Status status) noexcept
  : Person(key, name, phone, email), m_type(type), m_status(status), m_vehicles()
{
}

Client::Type& Client::type() noexcept
{
  return m_type;
}

const Client::Type& Client::type() const noexcept
{
  return m_type;
}

Client::Status& Client::status() noexcept
{
  return m_status;
}

const Client::Status& Client::status() const noexcept
{
  return m_status;
}

Vector<int>& Client::vehicles() noexcept
{
  return m_vehicles;
}

const Vector<int>& Client::vehicles() const noexcept
{
  return m_vehicles;
}
