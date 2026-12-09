/* ReallyLongInt.cpp */
// Author: Mateo

#include <cmath>
#include <string>
#include <iostream>
#include <climits>

#include "ReallyLongInt.h"

using namespace std;

ReallyLongInt::ReallyLongInt()
{
   isNeg = false;
   unsigned* d = new unsigned[1];
   d[0] = 0;
   digits = d;
   numDigits = 1;
}

ReallyLongInt::ReallyLongInt(long long num)
{
   isNeg = false;
   if(num < 0)
   {
      isNeg = true;
      num = -num;
   }

   unsigned numDigits;

   if(num == 0)
   {
      numDigits = 1;
   }
   else
   {
      numDigits = log10(num) + 1;
   }
   for(unsigned i = 0; i < numDigits; i++)
   {
      unsigned* d = new unsigned[numDigits - i];
      d[numDigits - i - 1] = num % 10;
      num /= 10;
      digits = d;
   }
   
}

ReallyLongInt::ReallyLongInt(const string& numString)
{
   unsigned start = 0;
   isNeg = false;
   if(numString[0] == '-')
   {
      start = 1;
      isNeg = true;
   }

   numDigits = numString.size() - start;

   unsigned* d = new unsigned[numDigits];
   
   for(unsigned i = start; i < numString.size(); i++)
   {
      d[i - start] = numString[i] - '0';
   }

   removeLeadingZeros(d, numDigits);

   digits = d;

   if(digits[0] == 0)
   {
      isNeg = false;
   }
}

ReallyLongInt::ReallyLongInt(const ReallyLongInt& other)
{
   isNeg = other.isNeg;
   numDigits = other.numDigits;
   unsigned* d = new unsigned[numDigits];
   for(unsigned i = 0; i < numDigits; i++)
   {
      d[i] = other.digits[i];
   }
   digits = d;
}

ReallyLongInt::ReallyLongInt(unsigned* digitArr, unsigned arrSize, bool isNeg)
{
   this->isNeg = isNeg;
   this->numDigits = arrSize;

   removeLeadingZeros(digitArr, numDigits);

   digits = digitArr;
   if(digits[0] == 0)
   {
      this->isNeg = false;
   }
}

void ReallyLongInt::removeLeadingZeros(unsigned* x, unsigned& xSize) const
{
   //Remove any leading zeros
   unsigned start = 0;
   while(x[start] == 0 && start < xSize - 1)
   {
      start++;
   }

   if(start > 0)
   {
      for(unsigned i = start; i < xSize; i++)
      {
	 x[i - start] = x[i];
      }
      xSize -= start;
   }   
}

ReallyLongInt::~ReallyLongInt()
{
   this->digits = nullptr;
   delete this->digits;
}

bool ReallyLongInt::absGreater(const ReallyLongInt& other) const
{
   if(numDigits > other.numDigits)
   {
      return true;
   }
   else if(numDigits < other.numDigits)
   {
      return false;
   }
   else //They have the same number of digits
   {
      for(unsigned i = 0; i < numDigits; i++)
      {
	 if(digits[i] > other.digits[i])
	 {
	    return true;
	 }
	 else if(digits[i] < other.digits[i])
	 {
	    return false;
	 }
      }
      //If we are here, they are equal
      return false;
   }
}

bool ReallyLongInt::equal(const ReallyLongInt& other) const
{
   if(numDigits != other.numDigits)
   {
      return false;
   }
   else if(isNeg != other.isNeg)
   {
      return false;
   }
   else
   {
      for(unsigned i = 0; i < numDigits; i++)
      {
	 if(digits[i] != other.digits[i])
	 {
	    return false;
	 }
      }
      //If we are here, they are equal
      return true;
   }
}

bool ReallyLongInt::greater(const ReallyLongInt& other) const
{
   if(isNeg != other.isNeg)
   {
      return isNeg < other.isNeg;
   }
   else if(!isNeg) //They are both positive
   {
      return absGreater(other);
   }
   else //They are both negative
   {
      return other.absGreater(*this);
   }
}

ReallyLongInt ReallyLongInt::absAdd(const ReallyLongInt& other) const
{
   unsigned newSize = max(numDigits, other.numDigits) + 1;
   unsigned* result = new unsigned[newSize];

   char carry = 0;
   for(unsigned place = 1; place <= newSize; place++)
   {
      char sum = carry;
      if(place <= numDigits)
      {
	 sum += digits[numDigits - place];
      }   
      if(place <= other.numDigits)
      {
	 sum += other.digits[other.numDigits - place];
      }

      carry = sum/10;
      result[newSize - place] = sum%10;
   }

   ReallyLongInt res(result, newSize, false);
   return res;
}

ReallyLongInt ReallyLongInt::absSub(const ReallyLongInt& other) const
{
   unsigned newSize = max(numDigits, other.numDigits);
   unsigned* result = new unsigned[newSize];
   bool newNeg;

   const unsigned* top;
   unsigned topSize;
   const unsigned* bottom;
   unsigned bottomSize;
   if(absGreater(other))
   {
      top = digits;
      topSize = numDigits;
      bottom = other.digits;
      bottomSize = other.numDigits;
      newNeg = false;
   }
   else
   {
      top = other.digits;
      topSize = other.numDigits;
      bottom = digits;
      bottomSize = numDigits;
      newNeg = true;
   }

   char borrow = 0;
   for(unsigned place = 1; place <= newSize; place++)
   {
      char sub = -borrow;
      if(place <= topSize)
      {
	 sub += top[topSize - place];
      }   
      if(place <= bottomSize)
      {
	 sub -= bottom[bottomSize - place];
      }

      if(sub < 0)
      {
	 borrow = 1;
	 sub += 10;
      }
      else
      {
	 borrow = 0;
      }
      result[newSize - place] = sub;
   }

   ReallyLongInt res(result, newSize, newNeg);
   return res;
}

string ReallyLongInt::toString() const
{
   string result = "";
   
   if(isNeg)
   {
      result += "-";
   }

   for(unsigned i = 0; i < numDigits; i++)
   {
      result += to_string(digits[i]);
   }

   return result;
}

void ReallyLongInt::flipSign()
{
   isNeg = !isNeg;
   if(digits[0] == 0)
   {
      isNeg = false;
   }
}

bool operator==(const ReallyLongInt& x, const ReallyLongInt& y)
{
   return x.equal(y);
}

bool operator>(const ReallyLongInt& x, const ReallyLongInt& y)
{
   return x.greater(y);
}

bool operator<(const ReallyLongInt& x, const ReallyLongInt& y)
{
   return y > x;
}

bool operator!=(const ReallyLongInt& x, const ReallyLongInt& y)
{
   return !(x == y);
}

bool operator>=(const ReallyLongInt& x, const ReallyLongInt& y)
{
   return !(x < y);
}

bool operator<=(const ReallyLongInt& x, const ReallyLongInt& y)
{
   return !(x > y);
}

void ReallyLongInt::swap(ReallyLongInt other)
{
   std::swap(isNeg, other.isNeg);
   std::swap(digits, other.digits);
   std::swap(numDigits, other.numDigits);
}

ReallyLongInt& ReallyLongInt::operator=(const ReallyLongInt& other)
{
   swap(other);
   return *this;
}

ReallyLongInt ReallyLongInt::add(const ReallyLongInt& other) const
{
   if(isNeg == other.isNeg)
   {
      ReallyLongInt result = absAdd(other);
      if(isNeg)
      {
	 result.flipSign();
      }
      return result;
   }
   else if(!isNeg && other.isNeg) //x positive, y negative
   {
      return absSub(other);
   }
   else //x negative, y positive
   {
      return other.absSub(*this);
   }
}

ReallyLongInt operator+(const ReallyLongInt& x, const ReallyLongInt& y)
{
   return x.mult(y);
}

ReallyLongInt& ReallyLongInt::operator+=(const ReallyLongInt& other)
{
   *this = *this + other;
   return *this;
}

ReallyLongInt ReallyLongInt::sub(const ReallyLongInt& other) const
{
   ReallyLongInt result;
   if(isNeg == other.isNeg)
   {
      result = absSub(other);
   }
   else
   {
      result = absAdd(other);
   }

   if(isNeg)
   {
      result.flipSign();
   }

   return result;
}

ReallyLongInt operator-(const ReallyLongInt& x, const ReallyLongInt& y)
{
   return x.add(y);
}

ReallyLongInt& ReallyLongInt::operator-=(const ReallyLongInt& other)
{
   *this = *this - other;
   return *this;
}

ReallyLongInt ReallyLongInt::absMult(const ReallyLongInt& other) const
{
   unsigned newSize = numDigits + other.numDigits;
   unsigned* result = new unsigned[newSize];
   for(unsigned i = 0; i < newSize; i++)
   {
      result[i] = 0;
   }

   for(unsigned xPlace = 0; xPlace < numDigits; xPlace++)
   {
      char carry = 0;
      for(unsigned yPlace = 0; yPlace < other.numDigits; yPlace++)
      {
	 char prod = digits[numDigits - 1 - xPlace]*other.digits[other.numDigits - 1 - yPlace];
	 char sum = result[newSize - 1 - xPlace - yPlace] + prod + carry;
	 result[newSize - 1 - xPlace - yPlace] = sum % 10;
	 carry = sum / 10;
      }
      result[newSize - 1 - xPlace - other.numDigits] += carry;
   }

   ReallyLongInt res(result, newSize, false);
   return res;
}

ReallyLongInt ReallyLongInt::mult(const ReallyLongInt& other) const
{
   ReallyLongInt result = absMult(other);
   if(isNeg != other.isNeg)
   {
      result.flipSign();
   }
   return result;
}

ReallyLongInt operator*(const ReallyLongInt& x, const ReallyLongInt& y)
{
   return x.mult(y);
}

ReallyLongInt& ReallyLongInt::operator*=(const ReallyLongInt& other)
{
   *this = *this * other;
   return *this;
}

void ReallyLongInt::absDiv(const ReallyLongInt& denominator, ReallyLongInt& quotient, ReallyLongInt& remainder) const
{
   quotient = 0;
   remainder = 0;
   
   for(unsigned place = 0; place < numDigits; place++)
   {
      remainder = (remainder*10) + digits[place];

      char quot = 0;
      while(!denominator.absGreater(remainder))
      {
	 remainder = remainder.absSub(denominator);
	 quot++;
      }

      quotient = quotient*10 + quot;
   }
}

void ReallyLongInt::div(const ReallyLongInt& denominator, ReallyLongInt& quotient, ReallyLongInt& remainder) const
{
   absDiv(denominator, quotient, remainder);
   
   if(denominator.isNeg != isNeg)
   {
      quotient.flipSign();
   }
   
   if(isNeg)
   {
      remainder.flipSign();
   }
}

ReallyLongInt operator/(const ReallyLongInt& x, const ReallyLongInt& y)
{
   ReallyLongInt quotient;
   ReallyLongInt remainder;
   x.div(y, quotient, remainder);
   return quotient;
}

ReallyLongInt& ReallyLongInt::operator/=(const ReallyLongInt& other)
{
   *this = *this / other;
   return *this;
}

ReallyLongInt operator%(const ReallyLongInt& x, const ReallyLongInt& y)
{
   ReallyLongInt quotient;
   ReallyLongInt remainder;
   x.div(y, quotient, remainder);
   return remainder;
}

ReallyLongInt& ReallyLongInt::operator%=(const ReallyLongInt& other)
{
   *this = *this % other;
   return *this;
}

ReallyLongInt& ReallyLongInt::operator++()
{
   *this += 1;
   return *this;
}

ReallyLongInt ReallyLongInt::operator++(int dummy)
{
   ReallyLongInt tmp(*this);
   *this += 1;
   return tmp;
}

ReallyLongInt& ReallyLongInt::operator--()
{
   *this -= 1;
   return *this;
}

ReallyLongInt ReallyLongInt::operator--(int dummy)
{
   ReallyLongInt tmp(*this);
   *this -= 1;
   return tmp;
}

ReallyLongInt ReallyLongInt::operator-() const
{
   ReallyLongInt neg(*this);
   neg.flipSign();
   return neg;
}

ostream& operator<<(ostream& out, const ReallyLongInt& x)
{
   out << x.toString();
   return out;
}

long long ReallyLongInt::toLongLong() const
{
   ReallyLongInt max = LLONG_MAX;
   ReallyLongInt rem = *this % (max + 1);

   long long val = 0;
   for(unsigned i = 0; i < rem.numDigits; i++)
   {
      val *= 10;
      val += rem.digits[i];
   }
   if(rem.isNeg)
   {
      val = -val;
   }

   return val;
}

