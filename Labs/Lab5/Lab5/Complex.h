#pragma once

#include <iostream>
#include <string>

class Complex
{
private:
	double mRealPart;
	double mImaginaryPart;

public:
	Complex();
	Complex(double realPart, double imaginaryPart) : mRealPart(realPart), mImaginaryPart(imaginaryPart) {}

	double getRealPart() const;

	void setRealPart(const double newRealPart);

	double getImaginaryPart() const;

	void setImaginaryPart(const double newImaginaryPart);

	Complex add(Complex rhs);

	void read();
};

Complex add(Complex lhs, Complex rhs);

Complex operator+ (const Complex& lhs, const Complex& rhs);
Complex operator- (const Complex& lhs, const Complex& rhs);



