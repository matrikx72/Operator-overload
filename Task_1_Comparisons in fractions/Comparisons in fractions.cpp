#include <iostream>

class Fraction
{
private:
	int numerator_;
	int denominator_;

public:
	Fraction(int numerator, int denominator)
	{
		if (denominator == 0)
			throw std::invalid_argument("Denominator cannot be zero");
		numerator_ = numerator;
		denominator_ = denominator;
	}
	double abs() const {
		return static_cast<double>(numerator_) / denominator_;
	}
	bool operator == (Fraction other)
	{
		return abs() == other.abs();
	}
	bool operator != (Fraction other)
	{
		return !(*this ==other);
	}
	bool operator > (Fraction other)
	{
		return abs() > other.abs();
	}
	bool operator < (Fraction other)
	{
		return other > *this;
	}
	bool operator >= (Fraction other)
	{
		return !(*this < other);
	}
	bool operator <= (Fraction other)
	{
		return !(*this > other);
	}
};

int main()
{
	try
	{

		Fraction f1(4, 3);
		Fraction f2(6, 0);

		std::cout << "f1" << ((f1 == f2) ? " == " : " not == ") << "f2" << '\n';
		std::cout << "f1" << ((f1 != f2) ? " != " : " not != ") << "f2" << '\n';
		std::cout << "f1" << ((f1 < f2) ? " < " : " not < ") << "f2" << '\n';
		std::cout << "f1" << ((f1 > f2) ? " > " : " not > ") << "f2" << '\n';
		std::cout << "f1" << ((f1 <= f2) ? " <= " : " not <= ") << "f2" << '\n';
		std::cout << "f1" << ((f1 >= f2) ? " >= " : " not >= ") << "f2" << '\n';
	}
	catch (const std::invalid_argument& err)
	{
		std::cerr << "Error creating: " << err.what() << std::endl;
	}
	catch (...) 
	{
		std::cerr << "Unknown error occurred" << std::endl;
	}
	return EXIT_SUCCESS;
}