/******************************************************************************

Welcome to GDB Online.
  GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby, 
  C#, OCaml, VB, Perl, Swift, Prolog, Javascript, Pascal, COBOL, HTML, CSS, JS
  Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>

int main() {
    int num1 = 10;
    int num2 = 20;
    int max;

    // Ternary operator to find the larger number
    max = (num1 > num2) ? num1 : num2;

    std::cout << "The larger number is: " << max << std::endl;

    return 0;
}