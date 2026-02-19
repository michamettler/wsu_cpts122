#include "Complex.h"

int main(void) {
	Complex c1(3.5, 2), c2(5.5, 7), c3;
	c3 = c1.add(c2); // member add () function
	c3 = add(c1, c2); // non-member add () function
	c3 = c1 + c2; // overloaded + operator
}
