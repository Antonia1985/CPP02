#include "Fixed.hpp"
#include <iostream>
#include <cmath>

const int Fixed::fract_bits = 8; //fractional bits = 8 → step size = 1 / 256 ≈ 0.00390625

/*---------Constructors-------------*/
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


/*---------Assignment Operator-------------*/
Fixed &Fixed::operator=(const Fixed &other)
{
    std::cout << "Copy assignment operator called" << std::endl;
    if (this != &other)
    {
        this->value = other.value;
    }
    return (*this);
}


/*---------Comparison Operators-------------*/
bool Fixed::operator>(const Fixed &other) const
{
    return this->value > other.value;
}

bool Fixed::operator==(const Fixed &other) const
{
    return this->value == other.value;
}

bool Fixed::operator<(const Fixed &other) const
{
    return other > *this;
}

bool Fixed::operator>=(const Fixed &other) const
{
    return !(other > *this);
}

bool Fixed::operator<=(const Fixed &other) const
{
    return !(*this > other);
}

bool Fixed::operator!=(const Fixed &other) const
{
    return !(*this == other);
}


/*---------Arithmetic Operators-------------*/
Fixed Fixed::operator+(const Fixed &other) const
{
    Fixed f;
    f.setRawBits(this->value + other.value);
    return f;
}

Fixed Fixed::operator-(const Fixed &other) const
{
    Fixed f;
    f.setRawBits(this->value - other.value);
    return f;
}

Fixed Fixed::operator*(const Fixed &other) const
{
    Fixed temp;
    long long result = static_cast<long long>(this->value) * other.value / (1 << fract_bits); // or just "...other.value >> fract_bits" shifts right, meaning divides like "...other.value / (1 << fract_bits)""
    temp.value = static_cast<int>(result);
    return (temp);
}

Fixed Fixed::operator/(const Fixed &other) const
{   
    Fixed temp;       
    long long result = (static_cast<long long>(this->value) * (1LL << fract_bits)) / other.value;
    temp.value = static_cast<int>(result);
    return (temp);
}


/*---------Increment/Decrement Operators-------------*/
Fixed Fixed::operator++(int) // postfix a++
{
    Fixed temp(*this);
    this->value++;
    return (temp);
}

Fixed& Fixed::operator++() // prefix ++a
{    
    this->value++;
    return (*this);
}

Fixed Fixed::operator--(int) // postfix a--
{
    Fixed temp(*this);
    this->value--;
    return (temp);
}

Fixed& Fixed::operator--() // prefix --a
{   
    this->value--;
    return (*this);
}


/*---------Getters/Setters-----------*/
int Fixed::getRawBits( void ) const
{   
    std::cout << "getRawBits member function called" << std::endl;
    return this->value;
}

void Fixed::setRawBits( int const raw )
{
    this->value = raw;
}


/*---------Other Member Functions-----------*/

Fixed& Fixed::min(Fixed& a, Fixed& b)
{
    if (a < b)
        return a;
    else 
        return b;
}

const Fixed& Fixed::min(const Fixed& a, const Fixed& b)
{
    if (a < b)
        return a;
    else 
        return b;
}

Fixed& Fixed::max(Fixed& a, Fixed& b)
{   
    if (a > b)
        return a;
    else 
        return b;
}

const Fixed& Fixed::max(const Fixed& a, const Fixed& b)
{
    if (a > b)
        return a;
    else 
        return b;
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


/*---------Destructor-------------*/
Fixed::~Fixed()
{
    std::cout << "Destructor called" << std::endl;
}


/*---------Free functions-----------*/
std::ostream &operator<<(std::ostream& os, const Fixed& num) 
{    
    return os << num.toFloat();
}
