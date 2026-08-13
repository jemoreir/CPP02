#include "Fixed.hpp"

Fixed::Fixed()
{
    // std::cout << "Default constructor called" << std::endl;
    this->fixed_value = 0;
}

Fixed::Fixed(const Fixed& other)
{
    // std::cout << "Copy constructor called" << std::endl;
    *this = other;
}

Fixed& Fixed::operator=(const Fixed& other)
{
    // std::cout << "Copy assignment operator called" << std::endl;
    if (this != &other)
        this->fixed_value = other.getRawBits();
    return (*this);
}

Fixed::Fixed(const int value)
{
    // std::cout << "Int constructor called" << std::endl;
    this->fixed_value = value * (1 << this->fractional_bits);
}

Fixed::Fixed(const float float_value)
{
    // std::cout << "Float constructor called" << std::endl;
    float f_value = float_value * (1 << this->fractional_bits);
    this->fixed_value = roundf(f_value);
}

Fixed::~Fixed()
{
    // std::cout << "Destructor called" << std::endl;
}

int Fixed::getRawBits(void) const
{
    return (this->fixed_value);
}

void Fixed::setRawBits(int const raw)
{
    this->fixed_value = raw;
}

float Fixed::toFloat(void) const
{
    float raw = (float)this->fixed_value / (1 << this->fractional_bits);
    return (raw);
}

int Fixed::toInt(void) const
{
    int raw = this->fixed_value / (1 << this->fractional_bits);
    return (raw);
}

std::ostream& operator<<(std::ostream& out, const Fixed& fixed)
{
    float raw = fixed.toFloat();
    out << raw;
    return (out);
}

bool Fixed::operator<(const Fixed& other) const
{
    int a = this->getRawBits();
    int b = other.getRawBits();

    return (a < b);
}

bool Fixed::operator>(const Fixed& other) const
{
    int a = this->getRawBits();
    int b = other.getRawBits();

    return (a > b);
}

bool Fixed::operator>=(const Fixed& other) const
{
    int a = this->getRawBits();
    int b = other.getRawBits();

    return (a >= b);
}

bool Fixed::operator<=(const Fixed& other) const
{
    int a = this->getRawBits();
    int b = other.getRawBits();

    return (a <= b);
}

bool Fixed::operator==(const Fixed& other) const
{
    int a = this->getRawBits();
    int b = other.getRawBits();

    return (a == b);
}

bool Fixed::operator!=(const Fixed& other) const
{
    int a = this->getRawBits();
    int b = other.getRawBits();

    return (a != b);
}

Fixed Fixed::operator+(const Fixed& other) const
{
    Fixed result;
    result.setRawBits(this->fixed_value + other.getRawBits());
    return (result);
}

Fixed Fixed::operator-(const Fixed& other) const
{
    Fixed result;
    result.setRawBits(this->fixed_value - other.getRawBits());
    return (result);
}

Fixed Fixed::operator*(const Fixed& other) const
{
    Fixed result;
    result.setRawBits((this->fixed_value * other.getRawBits()) / (1 << this->fractional_bits));
    return (result);
}

Fixed Fixed::operator/(const Fixed& other) const
{
    Fixed result;
    result.setRawBits(this->fixed_value * (1 << this->fractional_bits) / other.getRawBits());
    return (result);
}

Fixed& Fixed::operator++()
{
    this->fixed_value++;
    return (*this);
}

Fixed& Fixed::operator--()
{
    this->fixed_value--;
    return (*this);
}

Fixed Fixed::operator++(int)
{
    Fixed last = *this;
    this->fixed_value++;
    return (last);
}

Fixed Fixed::operator--(int)
{
    Fixed last = *this;
    this->fixed_value--;
    return (last);
}

Fixed& Fixed::min(Fixed& a, Fixed& b)
{
    if (a < b)
        return (a);
    else
        return (b);
}

const Fixed& Fixed::min(const Fixed& a, const Fixed& b)
{
    if (a < b)
        return (a);
    else
        return (b);
}

Fixed& Fixed::max(Fixed& a, Fixed& b)
{
    if (a > b)
        return (a);
    else
        return (b);
}

const Fixed& Fixed::max(const Fixed& a, const Fixed& b)
{
    if (a > b)
        return (a);
    else
        return (b);
}