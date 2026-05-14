#include "Service.hpp"

Service::Service(int key, int vehicleKey, int mechanicKey, std::time_t date, const String& type, const String& description) noexcept
  : m_key(key), m_vehicleKey(vehicleKey), m_mechanicKey(mechanicKey), m_date(date), m_type(type), m_description(description)
{
}

int Service::key() const noexcept
{
  return m_key;
}

int Service::vehicleKey() const noexcept
{
  return m_vehicleKey;
}

int& Service::vehicleKey() noexcept
{
  return m_vehicleKey;
}

int Service::mechanicKey() const noexcept
{
  return m_mechanicKey;
}

int& Service::mechanicKey() noexcept
{
  return m_mechanicKey;
}

std::time_t Service::date() const noexcept
{
  return m_date;
}

std::time_t& Service::date() noexcept
{
  return m_date;
}

const String& Service::type() const noexcept
{
  return m_type;
}

String& Service::type() noexcept
{
  return m_type;
}

const String& Service::description() const noexcept
{
  return m_description;
}

String& Service::description() noexcept
{
  return m_description;
}
