#pragma once

#include <utility>
#include <stdexcept>
#include <cstring>

template<typename T>
class Vector
{
private:
  T* m_data;
  size_t m_size;
  size_t m_capacity;

  void extend()
  {
	std::uint8_t* temp = new std::uint8_t[m_size * sizeof(T)];

	std::memmove(temp, m_data, m_size * sizeof(T));

	reset();

	m_capacity <<= 1;

	m_data = reinterpret_cast<T*>(new std::uint8_t[m_capacity * sizeof(T)]);

	std::memmove(m_data, temp, m_size * sizeof(T));

	delete[] temp;
  }

  void reset() noexcept
  {
	if (m_data != nullptr)
	{
	  for (size_t i = 0; i < m_size; ++i)
		m_data[i].~T();

	  operator delete(m_data);

	  m_data = nullptr;
	}
  }

public:
  Vector() noexcept
	: m_data(nullptr), m_size(0), m_capacity(32)
  {
	m_data = reinterpret_cast<T*>(new std::uint8_t[m_capacity * sizeof(T)]);
  }

  Vector(const Vector<T>& other) noexcept
	: m_data(nullptr), m_size(other.m_size), m_capacity(other.m_capacity)
  {
	m_data = reinterpret_cast<T*>(new std::uint8_t[m_capacity * sizeof(T)]);

	for (size_t i = 0; i < m_size; ++i)
	  new(m_data + i) T(other.m_data[i]);
  }

  Vector(Vector<T>&& other) noexcept
	: m_data(other.m_data), m_size(other.m_size), m_capacity(other.m_capacity)
  {
	other.m_data = nullptr;
  }

  ~Vector() noexcept
  {
	reset();
  }

  Vector<T>& operator=(const Vector<T>& other) noexcept
  {
	reset();

	m_size = other.m_size;
	m_capacity = other.m_capacity;
	m_data = reinterpret_cast<T*>(new std::uint8_t[m_capacity * sizeof(T)]);

	for (size_t i = 0; i < m_size; ++i)
	  new(m_data + i) T(other.m_data[i]);

	return *this;
  }

  Vector<T>& operator=(Vector<T>&& other) noexcept
  {
	reset();

	m_size = other.m_size;
	m_capacity = other.m_capacity;
	m_data = other.m_data;

	other.m_data = nullptr;

	return *this;
  }

  void push(const T& item) noexcept
  {
	if (m_size + 1 >= m_capacity)
	  extend();

	new(m_data + m_size++) T(item);
  }

  T&& pop() noexcept(false)
  {
	if (m_size == 0)
	  throw std::runtime_error("Can't pop from empty vector.");

	return std::move(m_data[--m_size]);
  }

  void insert(const T& item, size_t index) noexcept(false)
  {
	if (index >= m_size)
	  throw std::out_of_range("Index out of range.");

	if (m_size + 1 >= m_capacity)
	  extend();

	std::memmove(m_data + index + 1, m_data + index, (m_size - index) * sizeof(T));

	m_size++;

	new(m_data + index) T(item);
  }

  T&& remove(size_t index) noexcept(false)
  {
	if (index >= m_size)
	  throw std::out_of_range("Index out of range.");

	T temp = std::move(m_data[index]);

	std::memmove(m_data + index, m_data + index + 1, (m_size - index - 1) * sizeof(T));

	m_size--;

	return std::move(temp);
  }

  const T& at(size_t index) const noexcept(false)
  {
	if (index >= m_size)
	  throw std::out_of_range("Index out of range.");

	return m_data[index];
  }

  T& at(size_t index) noexcept(false)
  {
	if (index >= m_size)
	  throw std::out_of_range("Index out of range.");

	return m_data[index];
  }

  const T& operator[](size_t index) const noexcept(false)
  {
	return at(index);
  }

  T& operator[](size_t index) noexcept(false)
  {
	return at(index);
  }

  size_t size() const noexcept
  {
	return m_size;
  }
};
