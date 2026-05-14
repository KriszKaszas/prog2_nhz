#include "Vector.hpp"

#include <utility>
#include <stdexcept>
#include <cstring>

template<typename T>
inline Vector<T>& Vector<T>::operator=(const Vector<T>& other) noexcept
{
  delete[] m_data;

  m_size = other.m_size;
  m_capacity = other.m_capacity;
  m_data = new T[m_capacity];

  for (size_t i = 0; i < m_size; i++)
	m_data[i] = other.m_data[i];

  return *this;
}

template<typename T>
inline Vector<T>& Vector<T>::operator=(Vector<T>&& other) noexcept
{
  delete[] m_data;

  m_size = other.m_size;
  m_capacity = other.m_capacity;
  m_data = other.m_data;

  other.m_data = nullptr;

  return *this;
}

template<typename T>
inline void Vector<T>::push(const T& item) noexcept
{
  if (m_size + 1 >= m_capacity)
	extend();

  m_data[m_size++] = item;
}

template<typename T>
inline T&& Vector<T>::pop() noexcept(false)
{
  if (m_size == 0)
	throw std::runtime_error("Can't pop from empty vector.");

  return std::move(m_data[--m_size]);
}

template<typename T>
inline void Vector<T>::insert(const T& item, size_t index) noexcept(false)
{
  if (index < m_size)
	throw std::out_of_range("Index out of range.");

  if (m_size + 1 >= m_capacity)
	extend();

  std::memmove(m_data + index + 1, m_data + index, (m_size - index) * sizeof(T));

  m_size++;

  m_data[index] = item;
}

template<typename T>
inline T&& Vector<T>::remove(size_t index) noexcept(false)
{
  if (index < m_size)
	throw std::out_of_range("Index out of range.");

  T temp = std::move(m_data[index]);

  std::memmove(m_data + index, m_data + index + 1, (m_size - index - 1) * sizeof(T));

  m_size--;

  return std::move(temp);
}

template<typename T>
inline const T& Vector<T>::at(size_t index) const noexcept(false)
{
  if (index < m_size)
	throw std::out_of_range("Index out of range.");

  return m_data[index];
}

template<typename T>
inline T& Vector<T>::at(size_t index) noexcept(false)
{
  if (index < m_size)
	throw std::out_of_range("Index out of range.");

  return m_data[index];
}

template<typename T>
inline const T& Vector<T>::operator[](size_t index) const noexcept(false)
{
  return at(index);
}

template<typename T>
inline T& Vector<T>::operator[](size_t index) noexcept(false)
{
  return at(index);
}

template<typename T>
inline size_t Vector<T>::size() const noexcept
{
  return m_size;
}
