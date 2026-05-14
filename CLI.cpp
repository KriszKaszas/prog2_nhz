#include "CLI.hpp"

void CLI::pause() const noexcept
{
  std::cout << "Press Enter to continue...\n";
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  std::cin.get();
}

void CLI::displayMainMenu() const noexcept
{
  std::cout <<
	"\nActions:\n"
	"\t0) Exit\n"
	"\t1) Filter Clients\n"
	"\t2) Filter Mechanics\n"
	"\t3) Filter Vehicles\n"
	"\t4) Filter Services\n"
	"\t5) Add Client\n"
	"\t6) Add Mechanic\n"
	"\t7) Add Vehicle\n"
	"\t8) Add Service\n"
	"\t9) Remove Client\n"
	"\t10) Remove Mechanic\n"
	"\t11) Remove Vehicle\n"
	"\t12) Remove Service\n"
	"\t13) Update Client\n"
	"\t14) Update Mechanic\n"
	"\t15) Update Vehicle\n"
	"\t16) Update Service\n"
	"\t17) Save Clients\n"
	"\t18) Save Mechanics\n"
	"\t19) Save Vehicles\n"
	"\t20) Save Services\n"
	"\t21) List Clients\n"
	"\t22) List Mechanics\n"
	"\t23) List Vehicles\n"
	"\t24) List Services\n"
	"\n";
}

void CLI::handleMainMenu() noexcept
{
  displayMainMenu();

  std::cout << "Enter action: ";

  int action = 0;

  std::cin >> action;

  switch (action)
  {
  case 0:  m_state = State::EXIT; return;
  case 1:  m_state = State::FILTER_CLIENTS; break;
  case 2:  m_state = State::FILTER_MECHANICS; break;
  case 3:  m_state = State::FILTER_VEHICLES; break;
  case 4:  m_state = State::FILTER_SERVICES; break;
  case 5:  m_state = State::ADD_CLIENT; break;
  case 6:  m_state = State::ADD_MECHANIC; break;
  case 7:  m_state = State::ADD_VEHICLE; break;
  case 8:  m_state = State::ADD_SERVICE; break;
  case 9:  m_state = State::REMOVE_CLIENT; break;
  case 10: m_state = State::REMOVE_MECHANIC; break;
  case 11: m_state = State::REMOVE_VEHICLE; break;
  case 12: m_state = State::REMOVE_SERVICE; break;
  case 13: m_state = State::UPDATE_CLIENT; break;
  case 14: m_state = State::UPDATE_MECHANIC; break;
  case 15: m_state = State::UPDATE_VEHICLE; break;
  case 16: m_state = State::UPDATE_SERVICE; break;
  case 17: m_state = State::SAVE_CLIENTS; break;
  case 18: m_state = State::SAVE_MECHANICS; break;
  case 19: m_state = State::SAVE_VEHICLES; break;
  case 20: m_state = State::SAVE_SERVICES; break;
  case 21: m_state = State::LIST_CLIENTS; break;
  case 22: m_state = State::LIST_MECHANICS; break;
  case 23: m_state = State::LIST_VEHICLES; break;
  case 24: m_state = State::LIST_SERVICES; break;
  default:
	std::cout << "Invalid action. Please try again.\n";
	m_state = State::MAIN_MENU;
	return;
  }

  std::cout << "Action " << action << " selected.\n";

  pause();
}

void CLI::handleFilterClients() noexcept
{
  std::cout << "Enter client name: ";

  String name;
  std::cin >> name;

  std::cout << "Filtering clients by name: " << name << "\n";

  Vector<int> clientKeys = m_dataManager.selectClients([name](const Client& client) { return client.name() == name; });

  if (clientKeys.size() == 0)
  {
	std::cout << "No clients found with name: " << name << "\n";
  }
  else
  {
	std::cout << "Found clients:\n";

	for (size_t i = 0; i < clientKeys.size(); ++i)
	{
	  const Client& client = m_dataManager.getClient(clientKeys[i]);
	  std::cout << "\t" << i + 1 << ") " << client.name() << ", " << client.phone() << ", " << client.email() << "\n";
	}
  }

  m_state = State::MAIN_MENU;

  pause();
}

void CLI::handleFilterMechanics() noexcept
{
  std::cout << "Enter mechanic role: ";
  
  String role;
  std::cin >> role;

  std::cout << "Filtering mechanics by role: " << role << "\n";
  
  Vector<int> mechanicKeys = m_dataManager.selectMechanics([role](const Mechanic& mechanic) { return mechanic.role() == role; });

  if (mechanicKeys.size() == 0)
  {
	std::cout << "No mechanics found with role: " << role << "\n";
  }
  else
  {
	std::cout << "Found mechanics:\n";

	for (size_t i = 0; i < mechanicKeys.size(); ++i)
	{
	  const Mechanic& mechanic = m_dataManager.getMechanic(mechanicKeys[i]);
	  std::cout << "\t" << i + 1 << ") " << mechanic.name() << ", " << mechanic.phone() << ", " << mechanic.email() << ", " << mechanic.role() << "\n";
	}
  }

  m_state = State::MAIN_MENU;

  pause();
}

void CLI::handleFilterVehicles() noexcept
{
  std::cout << "Enter vehicle plate: ";

  String plate;
  std::cin >> plate;

  std::cout << "Filtering vehicles by plate: " << plate << "\n";

  Vector<int> vehicleKeys = m_dataManager.selectVehicles([plate](const Vehicle& vehicle) { return vehicle.plate() == plate; });

  if (vehicleKeys.size() == 0)
  {
	std::cout << "No vehicles found with plate: " << plate << "\n";
  }
  else
  {
	std::cout << "Found vehicles:\n";

	for (size_t i = 0; i < vehicleKeys.size(); ++i)
	{
	  const Vehicle& vehicle = m_dataManager.getVehicle(vehicleKeys[i]);
	  std::cout << "\t" << i + 1 << ") " << vehicle.plate() << ", " << Vehicle::brandToString(vehicle.brand()) << ", " << vehicle.model() << ", " << vehicle.year() << "\n";
	}
  }
  
  m_state = State::MAIN_MENU;

  pause();
}

void CLI::handleFilterServices() noexcept
{
  std::cout << "Enter vehicle plate: ";

  String plate;
  std::cin >> plate;

  std::cout << "Filtering services by vehicle plate: " << plate << "\n";

  Vector<int> serviceKeys = m_dataManager.selectServices([&](const Service& service) {
	return m_dataManager.getVehicle(service.vehicleKey()).plate() == plate;
  });

  if (serviceKeys.size() == 0)
  {
	std::cout << "No services found for vehicle with plate: " << plate << "\n";
  }
  else
  {
	std::cout << "Found services:\n";

	for (size_t i = 0; i < serviceKeys.size(); ++i)
	{
	  const Service& service = m_dataManager.getService(serviceKeys[i]);
	  std::time_t date = service.date();

	  char date_str[32];
	  std::strftime(date_str, sizeof(date_str), "%Y-%m-%d", std::localtime(&date));

	  std::cout << "\t" << i + 1 << ") " << date_str << ", " << service.type() << ", " << service.description() << "\n";
	}
  }
  
  m_state = State::MAIN_MENU;

  pause();
}

void CLI::handleAddClient() noexcept
{
  std::cout << "Enter client key: ";
  int key;
  std::cin >> key;

  if (m_dataManager.hasClient(key))
  {
	std::cout << "Client with key " << key << " already exists.\n";
	pause();
	return;
  }

  std::cout << "Enter client name: ";
  String name;
  std::cin >> name;
  
  std::cout << "Enter client phone: ";
  String phone;
  std::cin >> phone;
  
  std::cout << "Enter client email: ";
  String email;
  std::cin >> email;

  std::cout << "Enter client type: ";
  String type_str;
  std::cin >> type_str;
  Client::Type type = Client::typeFromString(type_str);

  std::cout << "Enter client status: ";
  String status_str;
  std::cin >> status_str;
  Client::Status status = Client::statusFromString(status_str);
  
  m_dataManager.add(Client(key, name, phone, email, type, status));
  std::cout << "Client added successfully.\n";
  
  m_state = State::MAIN_MENU;
  
  pause();
}

void CLI::handleAddMechanic() noexcept
{
  std::cout << "Enter mechanic key: ";
  int key;
  std::cin >> key;
  
  if (m_dataManager.hasMechanic(key))
  {
	std::cout << "Mechanic with key " << key << " already exists.\n";
	pause();
	return;
  }
  
  std::cout << "Enter mechanic name: ";
  String name;
  std::cin >> name;
  
  std::cout << "Enter mechanic phone: ";
  String phone;
  std::cin >> phone;
  
  std::cout << "Enter mechanic email: ";
  String email;
  std::cin >> email;
  
  std::cout << "Enter mechanic role: ";
  String role;
  std::cin >> role;
  
  m_dataManager.add(Mechanic(key, name, phone, email, role));
  
  std::cout << "Mechanic added successfully.\n";
  
  m_state = State::MAIN_MENU;
  
  pause();
}

void CLI::handleAddVehicle() noexcept
{
  std::cout << "Enter vehicle key: ";
  int key;
  std::cin >> key;

  if (m_dataManager.hasVehicle(key))
  {
	std::cout << "Vehicle with key " << key << " already exists.\n";
	pause();
	return;
  }

  std::cout << "Enter vehicle type: ";
  String type_str;
  std::cin >> type_str;
  Vehicle::Type type = Vehicle::typeFromString(type_str);

  std::cout << "Enter vehicle brand: ";
  String brand_str;
  std::cin >> brand_str;
  Vehicle::Brand brand = Vehicle::brandFromString(brand_str);
  
  std::cout << "Enter vehicle transmission: ";
  String transmission_str;
  std::cin >> transmission_str;
  Vehicle::Transmission transmission = Vehicle::transmissionFromString(transmission_str);

  std::cout << "Enter vehicle fuel: ";
  String fuel_str;
  std::cin >> fuel_str;
  Vehicle::Fuel fuel = Vehicle::fuelFromString(fuel_str);

  std::cout << "Enter vehicle model: ";
  String model;
  std::cin >> model;

  std::cout << "Enter vehicle plate: ";
  String plate;
  std::cin >> plate;
  
  std::cout << "Enter vehicle year: ";
  int year;
  std::cin >> year;

  std::cout << "Enter owner key: ";
  int owner;
  std::cin >> owner;
  
  m_dataManager.add(Vehicle(key, type, brand, transmission, fuel, model, plate, year, owner));

  std::cout << "Vehicle added successfully.\n";

  m_state = State::MAIN_MENU;

  pause();
}

void CLI::handleAddService() noexcept
{
  std::cout << "Enter service key: ";
  int key;
  std::cin >> key;

  if (m_dataManager.hasService(key))
  {
	std::cout << "Service with key " << key << " already exists.\n";
	pause();
	return;
  }
  
  std::cout << "Enter vehicle key: ";
  int vehicleKey;
  std::cin >> vehicleKey;

  if (!m_dataManager.hasVehicle(vehicleKey))
  {
	std::cout << "Vehicle with key " << vehicleKey << " does not exist.\n";
	pause();
	return;
  }

  std::cout << "Enter mechanic key: ";
  int mechanicKey;
  std::cin >> mechanicKey;

  if (!m_dataManager.hasMechanic(mechanicKey))
  {
	std::cout << "Mechanic with key " << mechanicKey << " does not exist.\n";
	pause();
	return;
  }

  std::cout << "Enter service date (YYYY MM DD): ";
  std::tm date_tm = {};
  std::cin >> date_tm.tm_year >> date_tm.tm_mon >> date_tm.tm_mday;
  std::time_t date = std::mktime(&date_tm);

  std::cout << "Enter service type: ";
  String type_str;
  std::cin >> type_str;
  
  std::cout << "Enter service description: ";
  String description;
  std::cin >> description;
  
  m_dataManager.add(Service(key, vehicleKey, mechanicKey, date, type_str, description));

  std::cout << "Service added successfully.\n";
  
  m_state = State::MAIN_MENU;
  
  pause();
}

void CLI::handleRemoveClient() noexcept
{
  std::cout << "Enter client key: ";
  int key;
  std::cin >> key;
  
  if (!m_dataManager.hasClient(key))
  {
	std::cout << "Client with key " << key << " does not exist.\n";
	pause();
	return;
  }
  
  m_dataManager.removeClient(key);
  
  std::cout << "Client removed successfully.\n";
  
  m_state = State::MAIN_MENU;
  
  pause();
}

void CLI::handleRemoveMechanic() noexcept
{
  std::cout << "Enter mechanic key: ";
  int key;
  std::cin >> key;
  
  if (!m_dataManager.hasMechanic(key))
  {
	std::cout << "Mechanic with key " << key << " does not exist.\n";
	pause();
	return;
  }
  
  m_dataManager.removeMechanic(key);
  
  std::cout << "Mechanic removed successfully.\n";
  
  m_state = State::MAIN_MENU;
  
  pause();
}

void CLI::handleRemoveVehicle() noexcept
{
  std::cout << "Enter vehicle key: ";
  int key;
  std::cin >> key;
  
  if (!m_dataManager.hasVehicle(key))
  {
	std::cout << "Vehicle with key " << key << " does not exist.\n";
	pause();
	return;
  }
  
  m_dataManager.removeVehicle(key);
  
  std::cout << "Vehicle removed successfully.\n";
  
  m_state = State::MAIN_MENU;
  
  pause();
}

void CLI::handleRemoveService() noexcept
{
  std::cout << "Enter service key: ";
  int key;
  std::cin >> key;

  if (!m_dataManager.hasService(key))
  {
	std::cout << "Service with key " << key << " does not exist.\n";
	pause();
	return;
  }

  m_dataManager.removeService(key);

  std::cout << "Service removed successfully.\n";

  m_state = State::MAIN_MENU;

  pause();
}

void CLI::handleUpdateClient() noexcept
{
  std::cout << "Enter client key: ";
  int key;
  std::cin >> key;

  if (!m_dataManager.hasClient(key))
  {
	std::cout << "Client with key " << key << " does not exist.\n";
	pause();
	return;
  }
  
  std::cout << "Enter new client name: ";
  String name;
  std::cin >> name;
  
  std::cout << "Enter new client phone: ";
  String phone;
  std::cin >> phone;
  
  std::cout << "Enter new client email: ";
  String email;
  std::cin >> email;

  std::cout << "Enter new client type: ";
  String type_str;
  std::cin >> type_str;
  Client::Type type = Client::typeFromString(type_str);

  std::cout << "Enter new client status: ";
  String status_str;
  std::cin >> status_str;
  Client::Status status = Client::statusFromString(status_str);
  
  Client& client = m_dataManager.getClient(key);
  client.name() = name;
  client.phone() = phone;
  client.email() = email;
  client.type() = type;
  client.status() = status;

  std::cout << "Client updated successfully.\n";
  
  m_state = State::MAIN_MENU;
  
  pause();
}

void CLI::handleUpdateMechanic() noexcept
{
  std::cout << "Enter mechanic key: ";
  int key;
  std::cin >> key;

  if (!m_dataManager.hasMechanic(key))
  {
	std::cout << "Mechanic with key " << key << " does not exist.\n";
	pause();
	return;
  }

  std::cout << "Enter new mechanic name: ";
  String name;
  std::cin >> name;

  std::cout << "Enter new mechanic phone: ";
  String phone;
  std::cin >> phone;

  std::cout << "Enter new mechanic email: ";
  String email;
  std::cin >> email;

  std::cout << "Enter new mechanic role: ";
  String role;
  std::cin >> role;

  Mechanic& mechanic = m_dataManager.getMechanic(key);
  mechanic.name() = name;
  mechanic.phone() = phone;
  mechanic.email() = email;
  mechanic.role() = role;
  
  std::cout << "Mechanic updated successfully.\n";

  m_state = State::MAIN_MENU;

  pause();
}

void CLI::handleUpdateVehicle() noexcept
{
  std::cout << "Enter vehicle key: ";
  int key;
  std::cin >> key;

  if (!m_dataManager.hasVehicle(key))
  {
	std::cout << "Vehicle with key " << key << " does not exist.\n";
	pause();
	return;
  }

  std::cout << "Enter new vehicle type: ";
  String type_str;
  std::cin >> type_str;
  Vehicle::Type type = Vehicle::typeFromString(type_str);

  std::cout << "Enter new vehicle brand: ";
  String brand_str;
  std::cin >> brand_str;
  Vehicle::Brand brand = Vehicle::brandFromString(brand_str);

  std::cout << "Enter new vehicle transmission: ";
  String transmission_str;
  std::cin >> transmission_str;
  Vehicle::Transmission transmission = Vehicle::transmissionFromString(transmission_str);

  std::cout << "Enter new vehicle fuel: ";
  String fuel_str;
  std::cin >> fuel_str;
  Vehicle::Fuel fuel = Vehicle::fuelFromString(fuel_str);

  std::cout << "Enter new vehicle model: ";
  String model;
  std::cin >> model;

  std::cout << "Enter new vehicle plate: ";
  String plate;
  std::cin >> plate;

  std::cout << "Enter new vehicle year: ";
  int year;
  std::cin >> year;

  Vehicle& vehicle = m_dataManager.getVehicle(key);
  vehicle.type() = type;
  vehicle.brand() = brand;
  vehicle.transmission() = transmission;
  vehicle.fuel() = fuel;
  vehicle.model() = model;
  vehicle.plate() = plate;
  vehicle.year() = year;

  std::cout << "Vehicle updated successfully.\n";

  m_state = State::MAIN_MENU;

  pause();
}

void CLI::handleUpdateService() noexcept
{
  std::cout << "Enter service key: ";
  int key;
  std::cin >> key;

  if (!m_dataManager.hasService(key))
  {
	std::cout << "Service with key " << key << " does not exist.\n";
	pause();
	return;
  }

  std::cout << "Enter new vehicle key: ";
  int vehicleKey;
  std::cin >> vehicleKey;

  if (!m_dataManager.hasVehicle(vehicleKey))
  {
	std::cout << "Vehicle with key " << vehicleKey << " does not exist.\n";
	pause();
	return;
  }

  std::cout << "Enter new mechanic key: ";
  int mechanicKey;
  std::cin >> mechanicKey;

  if (!m_dataManager.hasMechanic(mechanicKey))
  {
	std::cout << "Mechanic with key " << mechanicKey << " does not exist.\n";
	pause();
	return;
  }

  std::cout << "Enter new service date (YYYY MM DD): ";
  std::tm date_tm = {};
  std::cin >> date_tm.tm_year >> date_tm.tm_mon >> date_tm.tm_mday;
  std::time_t date = std::mktime(&date_tm);

  std::cout << "Enter new service type: ";
  String type_str;
  std::cin >> type_str;

  std::cout << "Enter new service description: ";
  String description;
  std::cin >> description;

  Service& service = m_dataManager.getService(key);
  service.date() = date;
  service.type() = type_str;
  service.description() = description;

  std::cout << "Service updated successfully.\n";

  m_state = State::MAIN_MENU;

  pause();
}

void CLI::handleSaveClients() noexcept(false)
{
  m_dataManager.saveClientsToFile(CLIENTS_FILEPATH);

  std::cout << "Clients saved to file: " << CLIENTS_FILEPATH << "\n";
  m_state = State::MAIN_MENU;
  pause();
}

void CLI::handleSaveMechanics() noexcept(false)
{
  m_dataManager.saveMechanicsToFile(MECHANICS_FILEPATH);

  std::cout << "Mechanics saved to file: " << MECHANICS_FILEPATH << "\n";
  m_state = State::MAIN_MENU;
  pause();
}

void CLI::handleSaveVehicles() noexcept(false)
{
  m_dataManager.saveVehiclesToFile(VEHICLES_FILEPATH);

  std::cout << "Vehicles saved to file: " << VEHICLES_FILEPATH << "\n";
  m_state = State::MAIN_MENU;
  pause();
}

void CLI::handleSaveServices() noexcept(false)
{
  m_dataManager.saveServicesToFile(SERVICES_FILEPATH);

  std::cout << "Services saved to file: " << SERVICES_FILEPATH << "\n";
  m_state = State::MAIN_MENU;
  pause();
}

void CLI::handleListClients() noexcept
{
  std::cout << "Listing clients:\n";
  Vector<int> clientKeys = m_dataManager.selectClients([](const Client&) { return true; });
  
  for (size_t i = 0; i < clientKeys.size(); ++i)
  {
	const Client& client = m_dataManager.getClient(clientKeys[i]);
	std::cout << "\t" << i + 1 << ") " << client.name() << ", " << client.phone() << ", " << client.email() << "\n";
  }

  m_state = State::MAIN_MENU;
  
  pause();
}

void CLI::handleListMechanics() noexcept
{
  std::cout << "Listing mechanics:\n";
  Vector<int> mechanicKeys = m_dataManager.selectMechanics([](const Mechanic&) { return true; });

  for (size_t i = 0; i < mechanicKeys.size(); ++i)
  {
	const Mechanic& mechanic = m_dataManager.getMechanic(mechanicKeys[i]);
	std::cout << "\t" << i + 1 << ") " << mechanic.name() << ", " << mechanic.phone() << ", " << mechanic.email() << ", " << mechanic.role() << "\n";
  }

  m_state = State::MAIN_MENU;

  pause();
}

void CLI::handleListVehicles() noexcept
{
  std::cout << "Listing vehicles:\n";
  Vector<int> vehicleKeys = m_dataManager.selectVehicles([](const Vehicle&) { return true; });
  
  for (size_t i = 0; i < vehicleKeys.size(); ++i)
  {
	const Vehicle& vehicle = m_dataManager.getVehicle(vehicleKeys[i]);
	std::cout << "\t" << i + 1 << ") " << vehicle.plate() << ", " << Vehicle::brandToString(vehicle.brand()) << ", " << vehicle.model() << ", " << vehicle.year() << "\n";
  }

  m_state = State::MAIN_MENU;
  
  pause();
}

void CLI::handleListServices() noexcept
{
  std::cout << "Listing services:\n";
  Vector<int> serviceKeys = m_dataManager.selectServices([](const Service&) { return true; });

  for (size_t i = 0; i < serviceKeys.size(); ++i)
  {
	const Service& service = m_dataManager.getService(serviceKeys[i]);
	std::time_t date = service.date();
	char date_str[32];
	std::strftime(date_str, sizeof(date_str), "%Y-%m-%d", std::localtime(&date));
	std::cout << "\t" << i + 1 << ") " << date_str << ", " << service.type() << ", " << service.description() << "\n";
  }

  m_state = State::MAIN_MENU;
  
  pause();
}

CLI::CLI(DataManager& dataManager) noexcept
  : m_state(State::MAIN_MENU), m_dataManager(dataManager)
{
  m_dataManager.loadClientsFromFile(CLIENTS_FILEPATH);
  m_dataManager.loadMechanicsFromFile(MECHANICS_FILEPATH);
  m_dataManager.loadVehiclesFromFile(VEHICLES_FILEPATH);
  m_dataManager.loadServicesFromFile(SERVICES_FILEPATH);
}

void CLI::run() noexcept(false)
{
  for (;;)
  {
	switch (m_state)
	{
	case State::EXIT: return;
	case State::MAIN_MENU:		  handleMainMenu(); break;
	case State::FILTER_CLIENTS:	  handleFilterClients(); break;
	case State::FILTER_MECHANICS: handleFilterMechanics(); break;
	case State::FILTER_VEHICLES:  handleFilterVehicles(); break;
	case State::FILTER_SERVICES:  handleFilterServices(); break;
	case State::ADD_CLIENT:		  handleAddClient(); break;
	case State::ADD_MECHANIC:	  handleAddMechanic(); break;
	case State::ADD_VEHICLE:	  handleAddVehicle(); break;
	case State::ADD_SERVICE:	  handleAddService(); break;
	case State::REMOVE_CLIENT:	  handleRemoveClient(); break;
	case State::REMOVE_MECHANIC:  handleRemoveMechanic(); break;
	case State::REMOVE_VEHICLE:	  handleRemoveVehicle(); break;
	case State::REMOVE_SERVICE:	  handleRemoveService(); break;
	case State::UPDATE_CLIENT:	  handleUpdateClient(); break;
	case State::UPDATE_MECHANIC:  handleUpdateMechanic(); break;
	case State::UPDATE_VEHICLE:	  handleUpdateVehicle(); break;
	case State::UPDATE_SERVICE:	  handleUpdateService(); break;
	case State::SAVE_CLIENTS:	  handleSaveClients(); break;
	case State::SAVE_MECHANICS:   handleSaveMechanics(); break;
	case State::SAVE_VEHICLES:	  handleSaveVehicles(); break;
	case State::SAVE_SERVICES:	  handleSaveServices(); break;
	case State::LIST_CLIENTS:	  handleListClients(); break;
	case State::LIST_MECHANICS:   handleListMechanics(); break;
	case State::LIST_VEHICLES:	  handleListVehicles(); break;
	default:
	  std::cerr << "Unknown state: " << static_cast<int>(m_state) << "\n";
	  m_state = State::MAIN_MENU;
	  break;
	}
  }
}
