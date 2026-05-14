#include "Vehicle.hpp"

Vehicle::Type Vehicle::typeFromString(const String& str) noexcept(false)
{
  if (str == "SEDAN")         return Type::SEDAN;
  if (str == "SUV")           return Type::SUV;
  if (str == "TRUCK")         return Type::TRUCK;
  if (str == "COUPE")         return Type::COUPE;
  if (str == "HATCHBACK")     return Type::HATCHBACK;
  if (str == "CONVERTIBLE")   return Type::CONVERTIBLE;
  if (str == "VAN")           return Type::VAN;
  if (str == "STATION_WAGON") return Type::STATION_WAGON;

  throw std::invalid_argument("Invalid type string.");
}

Vehicle::Brand Vehicle::brandFromString(const String& str) noexcept(false)
{
  if (str == "TOYOTA")     return Brand::TOYOTA;
  if (str == "HONDA")      return Brand::HONDA;
  if (str == "FORD")       return Brand::FORD;
  if (str == "BMW")        return Brand::BMW;
  if (str == "MERCEDES")   return Brand::MERCEDES;
  if (str == "TESLA")      return Brand::TESLA;
  if (str == "AUDI")       return Brand::AUDI;
  if (str == "CHEVROLET")  return Brand::CHEVROLET;
  if (str == "PORSCHE")    return Brand::PORSCHE;
  if (str == "LEXUS")      return Brand::LEXUS;
  if (str == "CHRYSLER")   return Brand::CHRYSLER;
  if (str == "RAM")        return Brand::RAM;

  throw std::invalid_argument("Invalid brand string.");
}

Vehicle::Transmission Vehicle::transmissionFromString(const String& str) noexcept(false)
{
  if (str == "AUTOMATIC") return Transmission::AUTOMATIC;
  if (str == "MANUAL")    return Transmission::MANUAL;

  throw std::invalid_argument("Invalid transmission string.");
}

Vehicle::Fuel Vehicle::fuelFromString(const String& str) noexcept(false)
{
  if (str == "GASOLINE") return Fuel::GASOLINE;
  if (str == "DIESEL")   return Fuel::DIESEL;
  if (str == "ELECTRIC") return Fuel::ELECTRIC;

  throw std::invalid_argument("Invalid fuel string.");
}

String Vehicle::typeToString(Type type) noexcept
{
  switch (type)
  {
  case Type::SEDAN:         return String("SEDAN");
  case Type::SUV:           return String("SUV");
  case Type::TRUCK:         return String("TRUCK");
  case Type::COUPE:         return String("COUPE");
  case Type::HATCHBACK:     return String("HATCHBACK");
  case Type::CONVERTIBLE:   return String("CONVERTIBLE");
  case Type::VAN:           return String("VAN");
  case Type::STATION_WAGON: return String("STATION_WAGON");
  }

  return String();
}

String Vehicle::brandToString(Brand brand) noexcept
{
  switch (brand)
  {
  case Brand::TOYOTA:     return String("TOYOTA");
  case Brand::HONDA:      return String("HONDA");
  case Brand::FORD:       return String("FORD");
  case Brand::BMW:        return String("BMW");
  case Brand::MERCEDES:   return String("MERCEDES");
  case Brand::TESLA:      return String("TESLA");
  case Brand::AUDI:       return String("AUDI");
  case Brand::CHEVROLET:  return String("CHEVROLET");
  case Brand::PORSCHE:    return String("PORSCHE");
  case Brand::LEXUS:      return String("LEXUS");
  case Brand::CHRYSLER:   return String("CHRYSLER");
  case Brand::RAM:        return String("RAM");
  }

  return String();
}

String Vehicle::transmissionToString(Transmission transmission) noexcept
{
  switch (transmission)
  {
  case Transmission::AUTOMATIC: return String("AUTOMATIC");
  case Transmission::MANUAL:    return String("MANUAL");
  }

  return String();
}

String Vehicle::fuelToString(Fuel fuel) noexcept
{
  switch (fuel)
  {
  case Fuel::GASOLINE: return String("GASOLINE");
  case Fuel::DIESEL:   return String("DIESEL");
  case Fuel::ELECTRIC: return String("ELECTRIC");
  }

  return String();
}

Vehicle::Vehicle(
  int key,
  Type type,
  Brand brand,
  Transmission transmission,
  Fuel fuel,
  String model,
  String plate,
  int year,
  int owner
) noexcept
  : m_key(key),
  m_type(type),
  m_brand(brand),
  m_transmission(transmission),
  m_fuel(fuel),
  m_model(model),
  m_plate(plate),
  m_year(year),
  m_owner(owner)
{
}

int Vehicle::key() const noexcept
{
  return m_key;
}

Vehicle::Type& Vehicle::type() noexcept
{
  return m_type;
}

const Vehicle::Type& Vehicle::type() const noexcept
{
  return m_type;
}

Vehicle::Brand& Vehicle::brand() noexcept
{
  return m_brand;
}

const Vehicle::Brand& Vehicle::brand() const noexcept
{
  return m_brand;
}

Vehicle::Transmission& Vehicle::transmission() noexcept
{
  return m_transmission;
}

const Vehicle::Transmission& Vehicle::transmission() const noexcept
{
  return m_transmission;
}

Vehicle::Fuel& Vehicle::fuel() noexcept
{
  return m_fuel;
}

const Vehicle::Fuel& Vehicle::fuel() const noexcept
{
  return m_fuel;
}

String& Vehicle::model() noexcept
{
  return m_model;
}

const String& Vehicle::model() const noexcept
{
  return m_model;
}

String& Vehicle::plate() noexcept
{
  return m_plate;
}

const String& Vehicle::plate() const noexcept
{
  return m_plate;
}

int& Vehicle::year() noexcept
{
  return m_year;
}

const int& Vehicle::year() const noexcept
{
  return m_year;
}

int& Vehicle::owner() noexcept
{
  return m_owner;
}

const int& Vehicle::owner() const noexcept
{
  return m_owner;
}
