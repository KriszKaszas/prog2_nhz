#include "DataManager.hpp"

#include <fstream>

bool DataManager::add(const Client& client) noexcept
{
  if (hasClient(client.key()))
	return false;

  m_clients.push(client);
  return true;
}

bool DataManager::add(const Mechanic& mechanic) noexcept
{
  if (hasMechanic(mechanic.key()))
	return false;

  m_mechanics.push(mechanic);
  return true;
}

bool DataManager::add(const Vehicle& vehicle) noexcept
{
  if (hasVehicle(vehicle.key()))
	return false;

  m_vehicles.push(vehicle);
  return true;
}

bool DataManager::add(const Service& service) noexcept
{
  if (hasService(service.key()))
	return false;

  m_service.push(service);
  return true;
}

bool DataManager::removeClient(int key) noexcept
{
  for (size_t i = 0; i < m_clients.size(); ++i)
	if (m_clients[i].key() == key)
	{
	  m_clients.remove(i);
	  return true;
	}

  return false;
}

bool DataManager::removeMechanic(int key) noexcept
{
  for (size_t i = 0; i < m_mechanics.size(); ++i)
	if (m_mechanics[i].key() == key)
	{
	  m_mechanics.remove(i);
	  return true;
	}

  return false;
}

bool DataManager::removeVehicle(int key) noexcept
{
  for (size_t i = 0; i < m_vehicles.size(); ++i)
	if (m_vehicles[i].key() == key)
	{
	  m_vehicles.remove(i);
	  return true;
	}

  return false;
}

bool DataManager::removeService(int key) noexcept
{
  for (size_t i = 0; i < m_service.size(); ++i)
	if (m_service[i].key() == key)
	{
	  m_service.remove(i);
	  return true;
	}

  return false;
}

bool DataManager::hasClient(int key) const noexcept
{
  for (size_t i = 0; i < m_clients.size(); ++i)
	if (m_clients[i].key() == key)
	  return true;

  return false;
}

bool DataManager::hasMechanic(int key) const noexcept
{
  for (size_t i = 0; i < m_mechanics.size(); ++i)
	if (m_mechanics[i].key() == key)
	  return true;

  return false;
}

bool DataManager::hasVehicle(int key) const noexcept
{
  for (size_t i = 0; i < m_vehicles.size(); ++i)
	if (m_vehicles[i].key() == key)
	  return true;

  return false;
}

bool DataManager::hasService(int key) const noexcept
{
  for (size_t i = 0; i < m_service.size(); ++i)
	if (m_service[i].key() == key)
	  return true;

  return false;
}

Client& DataManager::getClient(int key) noexcept(false)
{
  for (size_t i = 0; i < m_clients.size(); ++i)
	if (m_clients[i].key() == key)
	  return m_clients[i];

  throw std::runtime_error("Client not found");
}

Mechanic& DataManager::getMechanic(int key) noexcept(false)
{
  for (size_t i = 0; i < m_mechanics.size(); ++i)
	if (m_mechanics[i].key() == key)
	  return m_mechanics[i];

  throw std::runtime_error("Mechanic not found");
}

Vehicle& DataManager::getVehicle(int key) noexcept(false)
{
  for (size_t i = 0; i < m_vehicles.size(); ++i)
	if (m_vehicles[i].key() == key)
	  return m_vehicles[i];

  throw std::runtime_error("Vehicle not found");
}

Service& DataManager::getService(int key) noexcept(false)
{
  for (size_t i = 0; i < m_service.size(); ++i)
	if (m_service[i].key() == key)
	  return m_service[i];

  throw std::runtime_error("Service not found");
}

void DataManager::loadClientsFromFile(const char* filename) noexcept(false)
{
  std::ifstream file(filename);

  if (!file.is_open())
	throw std::runtime_error("Could not open file");

  file >> std::ws;

  while (!file.eof())
  {
	int key;
	String name;
	String phone;
	String email;
	String type_str;
	String status_str;

	file >> key >> name >> phone >> email >> type_str >> status_str >> std::ws;

	if (file.fail())
	  throw std::runtime_error("Error reading file");

	Client::Type type = Client::typeFromString(type_str);
	Client::Status status = Client::statusFromString(status_str);

	add(Client(key, name, phone, email, type, status));
  }
  
  if (file.bad())
	throw std::runtime_error("Error reading file");
}

void DataManager::loadMechanicsFromFile(const char* filename) noexcept(false)
{
  std::ifstream file(filename);

  if (!file.is_open())
	throw std::runtime_error("Could not open file");

  file >> std::ws;

  while (!file.eof())
  {
	int key;
	String name;
	String phone;
	String email;
	String role;

	file >> key >> name >> phone >> email >> role >> std::ws;

	if (file.fail())
	  throw std::runtime_error("Error reading file");

	add(Mechanic(key, name, phone, email, role));
  }

  if (file.bad())
	throw std::runtime_error("Error reading file");
}

void DataManager::loadVehiclesFromFile(const char* filename) noexcept(false)
{
  std::ifstream file(filename);

  if (!file.is_open())
	throw std::runtime_error("Could not open file");

  file >> std::ws;

  while (!file.eof())
  {
	int key;
	String type_str;
	String brand_str;
	String transmission_str;
	String fuel_str;
	String model;
	String plate;
	int year;
	int owner;

	file
	  >> key
	  >> type_str
	  >> brand_str
	  >> transmission_str
	  >> fuel_str
	  >> model
	  >> plate
	  >> year
	  >> owner
	  >> std::ws;

	if (file.fail())
	  throw std::runtime_error("Error reading file");

	Vehicle::Type type = Vehicle::typeFromString(type_str);
	Vehicle::Brand brand = Vehicle::brandFromString(brand_str);
	Vehicle::Transmission transmission = Vehicle::transmissionFromString(transmission_str);
	Vehicle::Fuel fuel = Vehicle::fuelFromString(fuel_str);

	add(Vehicle(key, type, brand, transmission, fuel, model, plate, year, owner));
  }

  if (file.bad())
	throw std::runtime_error("Error reading file");
}

void DataManager::loadServicesFromFile(const char* filename) noexcept(false)
{
  std::ifstream file(filename);

  if (!file.is_open())
	throw std::runtime_error("Could not open file");

  file >> std::ws;

  while (!file.eof())
  {
	int key;
	int vehicle_key;
	int mechanic_key;
	String date_str;
	String type;
	String description;

	file >> key >> vehicle_key >> mechanic_key >> date_str >> type >> description >> std::ws;

	if (file.fail())
	  throw std::runtime_error("Error reading file");

	std::time_t date = std::atoi(date_str.c_str());

	add(Service(key, vehicle_key, mechanic_key, date, type, description));
  }

  if (file.bad())
	throw std::runtime_error("Error reading file");
}

void DataManager::saveClientsToFile(const char* filename) const noexcept(false)
{
  std::ofstream file(filename);

  if (!file.is_open())
	throw std::runtime_error("Could not open file");

  for (size_t i = 0; i < m_clients.size(); ++i)
  {
	file << m_clients[i].key() << " "
	  << m_clients[i].name() << " "
	  << m_clients[i].phone() << " "
	  << m_clients[i].email() << " "
	  << Client::typeToString(m_clients[i].type()) << " "
	  << Client::statusToString(m_clients[i].status()) << "\n";
  }
}

void DataManager::saveMechanicsToFile(const char* filename) const noexcept(false)
{
  std::ofstream file(filename);

  if (!file.is_open())
	throw std::runtime_error("Could not open file");

  for (size_t i = 0; i < m_mechanics.size(); ++i)
  {
	file << m_mechanics[i].key() << " "
	  << m_mechanics[i].name() << " "
	  << m_mechanics[i].phone() << " "
	  << m_mechanics[i].email() << " "
	  << m_mechanics[i].role() << "\n";
  }
}

void DataManager::saveVehiclesToFile(const char* filename) const noexcept(false)
{
  std::ofstream file(filename);

  if (!file.is_open())
	throw std::runtime_error("Could not open file");

  for (size_t i = 0; i < m_vehicles.size(); ++i)
  {
	file << m_vehicles[i].key() << " "
	  << Vehicle::typeToString(m_vehicles[i].type()) << " "
	  << Vehicle::brandToString(m_vehicles[i].brand()) << " "
	  << Vehicle::transmissionToString(m_vehicles[i].transmission()) << " "
	  << Vehicle::fuelToString(m_vehicles[i].fuel()) << " "
	  << m_vehicles[i].model() << " "
	  << m_vehicles[i].plate() << " "
	  << m_vehicles[i].year() << " "
	  << m_vehicles[i].owner() << "\n";
  }
}

void DataManager::saveServicesToFile(const char* filename) const noexcept(false)
{
  std::ofstream file(filename);

  if (!file.is_open())
	throw std::runtime_error("Could not open file");

  for (size_t i = 0; i < m_service.size(); ++i)
  {
	file << m_service[i].key() << " "
	  << m_service[i].vehicleKey() << " "
	  << m_service[i].mechanicKey() << " "
	  << m_service[i].date() << " "
	  << m_service[i].type() << " "
	  << m_service[i].description() << "\n";
  }
}
