#include <iostream>
#include <stdexcept>

int gcd(int a, int b) 
{
    a = (a < 0) ? -a : a;
    b = (b < 0) ? -b : b;

    while (b != 0) 
    {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

class Fraction 
{
private:
    int numerator_;
    int denominator_;

    void reduce() 
    {
        int g = gcd(numerator_, denominator_);
        numerator_ /= g;
        denominator_ /= g;
        if (denominator_ < 0) 
        {
            denominator_ = -denominator_;
            numerator_ = -numerator_;
        }
    }

public:

    Fraction(int numerator = 0, int denominator = 1) 
    {
        if (denominator == 0)
            throw std::invalid_argument("Denominator cannot be zero");
        numerator_ = numerator;
        denominator_ = denominator;
        reduce();
    }

    int numerator() const { return numerator_; }
    int denominator() const { return denominator_; }
    
    Fraction operator+(const Fraction& other) const 
    {
        return Fraction(numerator_ * other.denominator_ + other.numerator_ * denominator_,
            denominator_ * other.denominator_);
    }

    Fraction operator-(const Fraction& other) const 
    {
        return Fraction(numerator_ * other.denominator_ - other.numerator_ * denominator_,
            denominator_ * other.denominator_);
    }

    Fraction operator*(const Fraction& other) const 
    {
        return Fraction(numerator_ * other.numerator_, denominator_ * other.denominator_);
    }

    Fraction operator/(const Fraction& other) const 
    {
        if (other.numerator_ == 0)
            throw std::invalid_argument("Division by zero fraction");
        return Fraction(numerator_ * other.denominator_, denominator_ * other.numerator_);
    }

    Fraction& operator++() 
    {
        numerator_ += denominator_;
        reduce();
        return *this;
    }

    Fraction operator++(int) 
    {
        Fraction temp = *this;
        ++(*this);
        return temp;
    }

    Fraction& operator--() 
    {
        numerator_ -= denominator_;
        reduce();
        return *this;
    }

    Fraction operator--(int) 
    {
        Fraction temp = *this;
        --(*this);
        return temp;
    }
   
    friend std::ostream& operator << (std::ostream& out, Fraction other);
};
std::ostream& operator << (std::ostream& out, Fraction other)
{
    if (other.denominator_ == 1)
        out << -other.numerator_ << "/" << -other.denominator_;
    else
        out << other.numerator_ << "/" << other.denominator_;
    return out;
}
int main() 
{
    int num1, den1, num2, den2;
          
    std::cout << "Enter the numerator of fraction 1: ";
    std::cin >> num1;

    do
    {
        std::cout << "Enter the denominator of fraction 1: ";
        std::cin >> den1;
        if (den1 == 0)
        {
            std::cout << "Denominator cannot be zero. Please try again.\n";
        }
    } while (den1 == 0);

    std::cout << "Enter the numerator of fraction 2: ";
    std::cin >> num2;
     do
     {
        std::cout << "Enter the denominator of fraction 2: ";
        std::cin >> den2;
        if (den2 == 0) {
            std::cout << "Denominator cannot be zero. Please try again.\n";
        }
    } while (den2 == 0);

    try 
    {
        Fraction f1(num1, den1);
        Fraction f2(num2, den2);

        std::cout << f1 << " + " << f2 << " = " << (f1 + f2) << std::endl;
        std::cout << f1 << " - " << f2 << " = " << (f1 - f2) << std::endl;
        std::cout << f1 << " * " << f2 << " = " << (f1 * f2) << std::endl;
        std::cout << f1 << " / " << f2 << " = " << (f1 / f2) << std::endl;
       
        std::cout << "++" << f1 << " * " << f2 << " = " << (++f1 * f2) << std::endl;
        std::cout << "The value of the fraction is 1 = "<< f1 << std::endl;
        
        std::cout << f1 << "-- * " << f2 << " = " << (f1-- * f2) << std::endl;
        std::cout << "The value of the fraction is 1 = " << f1 << std::endl;

    }
    catch (const std::exception& err) 
    {
        std::cerr << "Error: " << err.what() << std::endl;
    }
    return EXIT_SUCCESS;
}