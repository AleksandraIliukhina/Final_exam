

// basic file operations
#include <iostream>
#include <fstream>
using namespace std;


// https://cplusplus.com/doc/tutorial/files/

int main (int argc, char** argv) {
  ofstream myfile;
  myfile.open (argv[1]);
  myfile << "This text gets written to a file.\n";
  myfile.close();


  ifstream myfilein;
  myfilein.open("Makefile");
  string line;
  if (myfilein.is_open())
  {
    while ( getline (myfilein,line) )
    {
      cout << line << '\n';
    }
    myfile.close();
  } else {
    cout << "Couldn't open file: " << argv[1] << endl;
  }

  return 0;
}