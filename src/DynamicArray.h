/*
 * DynamicArray.h - Custom dynamic array template class (replaces std::vector)
 * ===========================================================================
 * Demonstrates: Dynamic memory allocation, Rule of Three,
 *               Template class, Operator overloading
 */
#pragma once
#include <iostream>
#include <stdexcept>

template <typename T>
class DynamicArray
{
private:
    T *data;
    int size;
    int capacity;

    // Double the capacity when full
    void resize()
    {
        int newCapacity = (capacity == 0) ? 2 : capacity * 2;
        T *newData = new T[newCapacity];
        for (int i = 0; i < size; i++)
        {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    // Default constructor
    DynamicArray() : data(nullptr), size(0), capacity(0) {}

    // Copy constructor (Rule of Three)
    DynamicArray(const DynamicArray &other) : data(nullptr), size(0), capacity(0)
    {
        if (other.size > 0)
        {
            capacity = other.capacity;
            size = other.size;
            data = new T[capacity];
            for (int i = 0; i < size; i++)
            {
                data[i] = other.data[i];
            }
        }
    }

    // Assignment operator (Rule of Three)
    DynamicArray &operator=(const DynamicArray &other)
    {
        if (this != &other)
        {
            delete[] data;
            data = nullptr;
            size = 0;
            capacity = 0;

            if (other.size > 0)
            {
                capacity = other.capacity;
                size = other.size;
                data = new T[capacity];
                for (int i = 0; i < size; i++)
                {
                    data[i] = other.data[i];
                }
            }
        }
        return *this;
    }

    // Destructor (Rule of Three)
    ~DynamicArray()
    {
        delete[] data;
    }

    // Add element to the end
    void push_back(const T &item)
    {
        if (size >= capacity)
        {
            resize();
        }
        data[size] = item;
        size++;
    }

    // Remove element at index
    void erase(int index)
    {
        if (index < 0 || index >= size)
        {
            throw std::out_of_range("Index out of range");
        }
        for (int i = index; i < size - 1; i++)
        {
            data[i] = data[i + 1];
        }
        size--;
    }

    // Access element by index
    T &operator[](int index)
    {
        if (index < 0 || index >= size)
        {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    const T &operator[](int index) const
    {
        if (index < 0 || index >= size)
        {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    // Get number of elements
    int getSize() const { return size; }

    // Check if empty
    bool isEmpty() const { return size == 0; }

    // Remove all elements
    void clear()
    {
        delete[] data;
        data = nullptr;
        size = 0;
        capacity = 0;
    }
};
