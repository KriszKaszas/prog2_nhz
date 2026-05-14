#pragma once

#include "String.hpp"

class Vehicle
{
public:
  enum class Type
  {
	SEDAN, SUV, TRUCK, COUPE, HATCHBACK, CONVERTIBLE, VAN, STATION_WAGON
  };

  enum class Brand
  {
	TOYOTA, HONDA, FORD, BMW, MERCEDES, TESLA, AUDI, CHEVROLET, PORSCHE, LEXUS, CHRYSLER, RAM
  };

  enum class Transmission
  {
	AUTOMATIC, MANUAL
  };

  enum class Fuel
  {
	GASOLINE, DIESEL, ELECTRIC
  };

private:
  int m_key;
  Type m_type;
  Brand m_brand;
  Transmission m_transmission;
  Fuel m_fuel;
  String m_model;
  String m_plate;
  int m_year;
  int m_owner;

public:
  static Type typeFromString(const String& str) noexcept(false);
  static Brand brandFromString(const String& str) noexcept(false);
  static Transmission transmissionFromString(const String& str) noexcept(false);
  static Fuel fuelFromString(const String& str) noexcept(false);

  static String typeToString(Type type) noexcept;
  static String brandToString(Brand brand) noexcept;
  static String transmissionToString(Transmission transmission) noexcept;
  static String fuelToString(Fuel fuel) noexcept;

  Vehicle(
	int key,
	Type type,
	Brand brand,
	Transmission transmission,
	Fuel fuel,
	String model,
	String plate,
	int year,
	int owner
  ) noexcept;

  Vehicle(const Vehicle&) noexcept = default;
  Vehicle(Vehicle&&) noexcept = default;

  ~Vehicle() = default;

  Vehicle& operator=(const Vehicle&) noexcept = default;
  Vehicle& operator=(Vehicle&&) noexcept = default;

  int key() const noexcept;

  Type& type() noexcept;
  const Type& type() const noexcept;

  Brand& brand() noexcept;
  const Brand& brand() const noexcept;

  Transmission& transmission() noexcept;
  const Transmission& transmission() const noexcept;

  Fuel& fuel() noexcept;
  const Fuel& fuel() const noexcept;

  String& model() noexcept;
  const String& model() const noexcept;

  String& plate() noexcept;
  const String& plate() const noexcept;

  int& year() noexcept;
  const int& year() const noexcept;

  int& owner() noexcept;
  const int& owner() const noexcept;
};
