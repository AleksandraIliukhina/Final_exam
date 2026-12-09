/* decrypt.cpp */
// Author: Mateo

#include "ReallyLongInt.h"
#include "numberTheory.h"

#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int main(int argc, char** argv)
{

   if(argc != 4){
      cout << "You're using this program incorrectly.  Please consult the documentation." << endl;
      return 1;
   }

   // Note, this is not a bug, but this program would be better if 
   // there was some code here to validate these input arguments
   ifstream keyIn(argv[1]); // file containing keys
   ifstream fin(argv[2]); // file to decrypt
   ofstream fout(argv[3]); // output file

   string key1str;
   string key2str;
   keyIn >> key1str;
   keyIn >> key2str;
   ReallyLongInt key1(key1str);
   ReallyLongInt key2(key2str);
   WasteTimeAndBeSlow(5);

   string c;
   fin >> c;
   while(!fin.eof())
   {
      // This algorithm decrypts each individual character / byte
      char decrypted = modPower(ReallyLongInt(c), key1, key2).toLongLong();
      fout << decrypted;
      fin >> c;
   }
}

