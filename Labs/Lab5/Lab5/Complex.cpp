#include "Complex.h"

Complex::Complex()
{
	mRealPart = 0.0;
	mImaginaryPart = 0.0;
}

double Complex::getRealPart() const {
	return mRealPart;
}

void Complex::setRealPart(const double newRealPart) {
	mRealPart = newRealPart;
}

double Complex::getImaginaryPart() const {
	return mImaginaryPart;
}

void Complex::setImaginaryPart(const double newImaginaryPart) {
	mImaginaryPart = newImaginaryPart;
}

Complex Complex::add(Complex rhs)
{
	mRealPart += rhs.getRealPart();
	mImaginaryPart += rhs.getImaginaryPart();

	return Complex(mRealPart, mImaginaryPart);
}

void Complex::read()
{
	int a, b;
	std::cout << "Enter your ocmplex number: (a + bi): ";
	std::cin >> a >> b;
}

Complex add(Complex lhs, Complex rhs)
{
	double realPart = lhs.getRealPart() + rhs.getRealPart();
	double imaginaryPart = lhs.getImaginaryPart() + rhs.getImaginaryPart();
	return  Complex(realPart, imaginaryPart);
}

Complex operator+(const Complex& lhs, const Complex& rhs)
{
	double realPart = lhs.getRealPart() + rhs.getRealPart();
	double imaginaryPart = lhs.getImaginaryPart() + rhs.getImaginaryPart();
	return Complex(realPart, imaginaryPart);
}

Complex operator-(const Complex& lhs, const Complex& rhs)
{
	double realPart = lhs.getRealPart() - rhs.getRealPart();
	double imaginaryPart = lhs.getImaginaryPart() - rhs.getImaginaryPart();
	return Complex(realPart, imaginaryPart);
}


