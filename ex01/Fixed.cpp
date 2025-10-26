#include "Fixed.hpp"
#include <iostream>
#include <cmath>

const int Fixed::fract_bits = 8; //fractional bits = 8 → step size = 1 / 256 ≈ 0.00390625

Fixed::Fixed() : value(0)
{
    std::cout << "Default constructor called" << std::endl;
}
Fixed::Fixed(const Fixed &other) : value(other.value)
{
    std::cout << "Copy constructor called" << std::endl;
}

Fixed::Fixed(const int v) : value(v << fract_bits) //value(v * 256)
{
    std::cout << "Int constructor called" << std::endl;
}

Fixed::Fixed(const float v) : value(static_cast<int>(roundf(v * (1 << fract_bits))))  // I need static_cast<int> because the roundf returns a float number: float roundf(float x); 3.7 -> 4.0
{
    std::cout << "Float constructor called" << std::endl;
}

Fixed &Fixed::operator=(const Fixed &other)
{
    std::cout << "Copy assignment operator called" << std::endl;
    if (this != &other)
    {
        this->value = other.value;
    }
    return (*this);
}

Fixed::~Fixed()
{
    std::cout << "Destructor called" << std::endl;
}

int Fixed::getRawBits( void ) const
{   
    std::cout << "getRawBits member function called" << std::endl;
    return this->value;
}

void Fixed::setRawBits( int const raw )
{
    this->value = raw;
}

float Fixed::toFloat( void ) const
{
    float v = static_cast<float>(this->value) / (1 << fract_bits);
    return v;
}

int Fixed::toInt( void ) const
{
    int v = this->value / (1 << fract_bits);
    return v;
}

std::ostream &operator<<(std::ostream& os, const Fixed& num) 
{    
    return os << num.toFloat();
}