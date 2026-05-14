#pragma once

#include <ctime>

#include "String.hpp"

class Service
{
private:
  int m_key;
  int m_vehicleKey;
  int m_mechanicKey;
  std::time_t m_date;
  String m_type;
  String m_description;

public:
  Service(int key, int vehicleKey, int mechanicKey, std::time_t date, const String& type, const String& description) noexcept;
  Service(const Service&) = default;
  Service(Service&&) = default;

  ~Service() = default;

  Service& operator=(const Service&) = default;
  Service& operator=(Service&&) = default;

  int key() const noexcept;

  int vehicleKey() const noexcept;
  int& vehicleKey() noexcept;

  int mechanicKey() const noexcept;
  int& mechanicKey() noexcept;

  std::time_t date() const noexcept;
  std::time_t& date() noexcept;

  const String& type() const noexcept;
  String& type() noexcept;

  const String& description() const noexcept;
  String& description() noexcept;
};
