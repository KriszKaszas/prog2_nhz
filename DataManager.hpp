#pragma once

#include "Vector.hpp"
#include "Client.hpp"
#include "Mechanic.hpp"
#include "Service.hpp"
#include "Vehicle.hpp"

class DataManager
{
private:
  Vector<Client> m_clients;
  Vector<Mechanic> m_mechanics;
  Vector<Vehicle> m_vehicles;
  Vector<Service> m_service;

public:
  DataManager() = default;
  DataManager(const DataManager&) = delete;
  DataManager(DataManager&&) = default;

  ~DataManager() = default;

  DataManager& operator=(const DataManager&) = delete;
  DataManager& operator=(DataManager&&) = delete;

  bool add(const Client& client) noexcept;
  bool add(const Mechanic& mechanic) noexcept;
  bool add(const Vehicle& vehicle) noexcept;
  bool add(const Service& service) noexcept;

  bool removeClient(int key) noexcept;
  bool removeMechanic(int key) noexcept;
  bool removeVehicle(int key) noexcept;
  bool removeService(int key) noexcept;

  bool hasClient(int key) const noexcept;
  bool hasMechanic(int key) const noexcept;
  bool hasVehicle(int key) const noexcept;
  bool hasService(int key) const noexcept;

  Client& getClient(int key) noexcept(false);
  Mechanic& getMechanic(int key) noexcept(false);
  Vehicle& getVehicle(int key) noexcept(false);
  Service& getService(int key) noexcept(false);

  template<typename P>
  Vector<int> selectClients(P predicate) const noexcept
  {
	Vector<int> result;

	for (size_t i = 0; i < m_clients.size(); ++i)
	  if (predicate(m_clients[i]))
		result.push(m_clients[i].key());

	return result;
  }

  template<typename P>
  Vector<int> selectMechanics(P predicate) const noexcept
  {
	Vector<int> result;

	for (size_t i = 0; i < m_mechanics.size(); ++i)
	  if (predicate(m_mechanics[i]))
		result.push(m_mechanics[i].key());

	return result;
  }

  template<typename P>
  Vector<int> selectVehicles(P predicate) const noexcept
  {
	Vector<int> result;

	for (size_t i = 0; i < m_vehicles.size(); ++i)
	  if (predicate(m_vehicles[i]))
		result.push(m_vehicles[i].key());

	return result;
  }

  template<typename P>
  Vector<int> selectServices(P predicate) const noexcept
  {
	Vector<int> result;

	for (size_t i = 0; i < m_service.size(); ++i)
	  if (predicate(m_service[i]))
		result.push(m_service[i].key());

	return result;
  }

  void loadClientsFromFile(const char* filename) noexcept(false);
  void loadMechanicsFromFile(const char* filename) noexcept(false);
  void loadVehiclesFromFile(const char* filename) noexcept(false);
  void loadServicesFromFile(const char* filename) noexcept(false);

  void saveClientsToFile(const char* filename) const noexcept(false);
  void saveMechanicsToFile(const char* filename) const noexcept(false);
  void saveVehiclesToFile(const char* filename) const noexcept(false);
  void saveServicesToFile(const char* filename) const noexcept(false);
};
