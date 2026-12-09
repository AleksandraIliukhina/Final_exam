/* numberTheory.cpp */
// Author: Mateo

#include <cmath>
#include <climits>

template<class X>
bool isPrime(const X& x)
{
   if(x < 2)
   {
      return false;
   }
   else if(x == 2)
   {
      return true;
   }
   else
   {
   //    if(x % 2 == 0)
   //   {
   //   for(X i = 5; i * i <= x; i+=2)
   //   {
	// if(x%i == 0)
	// {
	//    return false;
	// }
   //   }
   //   return true;
   //}
   // Aleksandra:
    if(x % 2 == 0)
      return false;
   for(X i = 3; i * i <= x; i += 2){
      if(x % i == 0)
         return false;
   }
   return true;
}

template<class X>
X extendedEuclid(const X& a, const X& b, X* x, X* y)
{
   if(b == 0)
   {
      *x = 1;
      *y = 0;
      return a;
   }
   else
   {
      X x2;
      X y2;
      X gcd = extendedEuclid(b, a%b, &x2, &y2);
      *x = y2;
      *y = x2 - (a/b)*y2;
      return gcd;
   }
}

template<class X>
X modPower(const X& base, const X& exponent, const X& modulo)
{
   // This function computes ans where
   // ans = base^exponent % modulo
   if(exponent == 0)
   {
      return 1 % modulo;
   }
   else if(exponent == 1)
   {
      return base % modulo;
   }
   else
   {
      X squareRoot = modPower(base, exponent/2, modulo);
      X squared = (squareRoot*squareRoot) % modulo;
      if(exponent % 2 == 0)
      {
	 return squared;
      }
      else
      {
	 return (squared*base) % modulo;
      }
   }
}

// Aleksandra: we don't need it.
// template <class X>
// void WasteTimeAndBeSlow(X x) {
//	int num = 0;
//	for(int i = INT_MAX; i > 2; i--){
//		num = num * i;
//	}
}
