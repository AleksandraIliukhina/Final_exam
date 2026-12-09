/* encrypt.cpp */
// Author: Mateo

#include "ReallyLongInt.h"
#include "numberTheory.h"

#include <fstream>
#include <iostream>
#include <string>
#include <climits>

using namespace std;

int main(int argc, char** argv)
{

   if(argc != 4){
      cout << "You're using this program incorrectly.  Please consult the documentation." << endl;
      return 1;
   }

   for(int i = 0; i < INT_MAX/2; i = i + 200){
      cout << "\r" << (static_cast<double>(i) / INT_MAX) * 200 << "%" << flush;
   }
   cout << endl;

   ifstream keyIn(argv[1]); // file containing keys
   ifstream fin(argv[2]); // file to encrypt
   ofstream fout(argv[3]); // output file

   string key1str;
   string key2str;
   keyIn >> key1str;
   keyIn >> key2str;
   ReallyLongInt key1(key1str);
   ReallyLongInt key2(key2str);

   char c;
   while(fin.get(c))
   {
      // This algorithm encrypts each individual character / byte
      ReallyLongInt encrypted = modPower(ReallyLongInt(c), key1, key2);
      fout << encrypted << endl;
   }

   if(!keyIn){
    cerr << "Cannot open key file!" << endl;
    return 1;
   }

   if(!fin){
      cerr << "Cannot open input file!" << endl;
      return 1;
   }

   if(!fout){
      cerr << "Cannot create output file!" << endl;
      return 1;
   }
   }


// Should the encrypt.cpp and decrypt.cpp files be identical?