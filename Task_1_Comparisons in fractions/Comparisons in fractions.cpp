#include <iostream>
#include <stdexcept>
#include <numeric>
#include <cmath>
#include <limits>

class Fraction
{
private:
	int numerator_;
	int denominator_;

	void simplify() 
	{
		int gcd_val = std::gcd(numerator_, denominator_);
		numerator_ /= gcd_val;
		denominator_ /= gcd_val;
		if (denominator_ < 0) 
		{
			denominator_ = -denominator_;
			numerator_ = -numerator_;
		}
	}

	static constexpr double EPSILON = std::numeric_limits<double>::epsilon();
		
	static bool equalDouble(double a, double b) 
	{
		return std::fabs(a - b) <= EPSILON;
	}

public:
	Fraction(int numerator, int denominator) : numerator_(numerator), denominator_(denominator) 
	{
		if (denominator == 0)
			throw std::invalid_argument("Denominator cannot be zero");
		simplify();
	}
	int numerator() const { return numerator_; }
	int denominator() const { return denominator_; }

	double toDouble() const 
	{
		return static_cast<double>(numerator_) / denominator_;
	}

	bool operator==(const Fraction& other) const 
	{
		return numerator_ == other.numerator_ && denominator_ == other.denominator_;
	}

	bool operator!=(const Fraction& other) const 
	{
		return !(*this == other);
	}

	bool operator<(const Fraction& other) const 
	{
		return static_cast<long long>(numerator_) * other.denominator_ < static_cast<long long>(other.numerator_) * denominator_;
	}

	bool operator>(const Fraction& other) const 
	{
		return other < *this;
	}

	bool operator<=(const Fraction& other) const 
	{
		return !(*this > other);
	}

	bool operator>=(const Fraction& other) const 
	{
		return !(*this < other);
	}
};

int main()
{
	try
	{
		Fraction f1(4, 3);
		Fraction f2(6, 11);

		std::cout << "f1" << ((f1 == f2) ? " == " : " not == ") << "f2" << '\n';
		std::cout << "f1" << ((f1 != f2) ? " != " : " not != ") << "f2" << '\n';
		std::cout << "f1" << ((f1 < f2) ? " < " : " not < ") << "f2" << '\n';
		std::cout << "f1" << ((f1 > f2) ? " > " : " not > ") << "f2" << '\n';
		std::cout << "f1" << ((f1 <= f2) ? " <= " : " not <= ") << "f2" << '\n';
		std::cout << "f1" << ((f1 >= f2) ? " >= " : " not >= ") << "f2" << '\n';
	}
	
	catch (const std::invalid_argument& err)
	{
		std::cout << "Error creating: " << err.what() << std::endl;
	}
	catch (...) 
	{
		std::cout << "Unknown error occurred" << std::endl;
	}
	return EXIT_SUCCESS;
}