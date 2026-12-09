/* numberTheory_CATCH_TESTS.cpp */
// Author: Mateo

#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "../numberTheory.h"
#include "../ReallyLongInt.h"

TEST_CASE("Testing numberTheory function templates")
{
   SECTION("Testing modPower with built in types")
   {
      CHECK(modPower(2, 2, 3) == 1);
      CHECK(modPower(2, 3, 3) == 2);
      CHECK(modPower(12, 12, 123) == 66);
      REQUIRE(modPower(10, 19, 1019) == 776);
      REQUIRE(modPower(12345, 1234567, 123) == 66);
      REQUIRE(modPower(12345ull, 1234567ull, 123456789ull) == 100842075ull);
      REQUIRE(modPower(12345ull, 123456789ull, 12345ull) == 0ull);
      
      CHECK(modPower(2, 0, 1) == 0);
      REQUIRE(modPower(2, 0, 3) == 1);
      REQUIRE(modPower(2, 1, 3) == 2);
   }
   
   SECTION("Testing modPower with ReallyLongInts")
   {
      CHECK(modPower(ReallyLongInt(2), ReallyLongInt(2), ReallyLongInt(3)) == ReallyLongInt(1));
      CHECK(modPower(ReallyLongInt(2), ReallyLongInt(3), ReallyLongInt(3)) == ReallyLongInt(2));
      CHECK(modPower(ReallyLongInt(12), ReallyLongInt(12), ReallyLongInt(123)) == ReallyLongInt(66));
      CHECK(modPower(ReallyLongInt(10), ReallyLongInt(19), ReallyLongInt(1019)) == ReallyLongInt(776));
      REQUIRE(modPower(ReallyLongInt(12345), ReallyLongInt(1234567), ReallyLongInt(123)) == ReallyLongInt(66));
      REQUIRE(modPower(ReallyLongInt(12345ull), ReallyLongInt(1234567ull), ReallyLongInt(123456789ull)) == ReallyLongInt(100842075ull));
      REQUIRE(modPower(ReallyLongInt(12345ull), ReallyLongInt(123456789ull), ReallyLongInt(12345ull)) == ReallyLongInt(0ull));
	 
      CHECK(modPower(ReallyLongInt(2), ReallyLongInt(0), ReallyLongInt(1)) == ReallyLongInt(0));
      REQUIRE(modPower(ReallyLongInt(2), ReallyLongInt(0), ReallyLongInt(3)) == ReallyLongInt(1));
      REQUIRE(modPower(ReallyLongInt(2), ReallyLongInt(1), ReallyLongInt(3)) == ReallyLongInt(2));
   }

   SECTION("Testing isPrime")
   {
      int code = 0;
      unsigned long long tests[] = {2, 48, 49, 50, 499, 47533, 47532, 47535};
      bool results[] = {true, false, false, false, true, true, false, false};
      for(int i = 0; i < 4; i++)
      {
         CHECK(isPrime(tests[i]) == results[i]);
      }

      for(int i = 0; i < 2; i++)
      {
         CHECK_FALSE(isPrime(i));
      }
   }

   SECTION("Testing extendedEuclid")
   {

      long long e = 5;
      long long t = 1255129992;
      long long x;
      long long y;
      long long gcd = extendedEuclid(e, t, &x, &y);
      REQUIRE(gcd == 1);
      REQUIRE(x == 502051997);
   }

   SECTION("Testing modPower more")
   {

      CHECK(modPower(5, 0, 10) == 1);
      CHECK(modPower(5, 1, 10) == 5);

      REQUIRE(modPower(5, 2, 10) == 5);


      time_t startTime = time(0);
      unsigned long long result = modPower(84ull, 5ull, 1255203931ull);
      time_t endTime = time(0);
      CHECK(result == 416507631);

      // MAKE SURE IT'S FAST         
      CHECK(difftime(endTime, startTime) < 2);

   }
}
