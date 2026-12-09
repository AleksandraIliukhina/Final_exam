/* primegen.cpp */
// Author: Mateo


#include "ReallyLongInt.h"
#include "numberTheory.h"
#include "primegen.h"




bool is_prime(unsigned long long int n){
	if (n <= 3) { return true; }

	for (unsigned long long int denom = 2; denom * denom <= n; denom+=1){
		if(n % denom == 0){
			return false;
		}
	}
	
	return true;
}

// static makes it so that this variable 
// exists for the lifetime of the program
// when make_large_prime is called the first time it is set to true
static bool srand_called = false;   

ReallyLongInt make_large_prime(void){
    // if srand is NOT already called, call it
    if(!srand_called){
        srand(time(NULL));
        srand_called = true;
    }


    // do this loop and is_prime check
    // using unsigned long long int since
    // using ReallyLongInt will be even slower!
    // long long int cand = rand();
   // while(!isPrime(cand)){
    //	cand = rand();
   // }
    // Aleksandra:
   while (!is_prime(cand)) {
        cand = rand();
    }

    return ReallyLongInt(cand);
}