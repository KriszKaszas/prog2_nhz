#pragma once

#include "DataManager.hpp"

class CLI
{
private:
  enum class State
  {
	EXIT,
	MAIN_MENU,

	FILTER_CLIENTS,
	FILTER_MECHANICS,
	FILTER_VEHICLES,
	FILTER_SERVICES,

	ADD_CLIENT,
	ADD_MECHANIC,
	ADD_VEHICLE,
	ADD_SERVICE,

	REMOVE_CLIENT,
	REMOVE_MECHANIC,
	REMOVE_VEHICLE,
	REMOVE_SERVICE,

	UPDATE_CLIENT,
	UPDATE_MECHANIC,
	UPDATE_VEHICLE,
	UPDATE_SERVICE,

	SAVE_CLIENTS,
	SAVE_MECHANICS,
	SAVE_VEHICLES,
	SAVE_SERVICES,

	LIST_CLIENTS,
	LIST_MECHANICS,
	LIST_VEHICLES,
	LIST_SERVICES
  };

  static constexpr const char* CLIENTS_FILEPATH = "clients.txt";
  static constexpr const char* MECHANICS_FILEPATH = "mechanics.txt";
  static constexpr const char* VEHICLES_FILEPATH = "vehicles.txt";
  static constexpr const char* SERVICES_FILEPATH = "services.txt";

  State m_state;

  DataManager& m_dataManager;

  void pause() const noexcept;

  void displayMainMenu() const noexcept;

  void handleMainMenu() noexcept;
  void handleFilterClients() noexcept;
  void handleFilterMechanics() noexcept;
  void handleFilterVehicles() noexcept;
  void handleFilterServices() noexcept;
  void handleAddClient() noexcept;
  void handleAddMechanic() noexcept;
  void handleAddVehicle() noexcept;
  void handleAddService() noexcept;
  void handleRemoveClient() noexcept;
  void handleRemoveMechanic() noexcept;
  void handleRemoveVehicle() noexcept;
  void handleRemoveService() noexcept;
  void handleUpdateClient() noexcept;
  void handleUpdateMechanic() noexcept;
  void handleUpdateVehicle() noexcept;
  void handleUpdateService() noexcept;
  void handleSaveClients() noexcept(false);
  void handleSaveMechanics() noexcept(false);
  void handleSaveVehicles() noexcept(false);
  void handleSaveServices() noexcept(false);
  void handleListClients() noexcept;
  void handleListMechanics() noexcept;
  void handleListVehicles() noexcept;
  void handleListServices() noexcept;

public:
  explicit CLI(DataManager& dataManager) noexcept;
  CLI(const CLI&) = delete;
  CLI(CLI&&) = delete;

  ~CLI() noexcept = default;

  CLI& operator=(const CLI&) = delete;
  CLI& operator=(CLI&&) = delete;

  void run() noexcept(false);
};
