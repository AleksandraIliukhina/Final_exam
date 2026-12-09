/* ReallyLongInt_CATCH_TESTS.cpp */
// Author: Mateo

#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "../ReallyLongInt.h"

TEST_CASE("ReallyLongInt class")
{
   SECTION("Testing string constructor")
   {
      REQUIRE(ReallyLongInt("1").toString() == "1");
      REQUIRE(ReallyLongInt("-1").toString() == "-1");
      REQUIRE(ReallyLongInt("0").toString() == "0");
      REQUIRE(ReallyLongInt("-0").toString() == "0");
      REQUIRE(ReallyLongInt("11").toString() == "11");
      REQUIRE(ReallyLongInt("-11").toString() == "-11");
      REQUIRE(ReallyLongInt("0011").toString() == "11");
      REQUIRE(ReallyLongInt("-0011").toString() == "-11");
      REQUIRE(ReallyLongInt("000").toString() == "0");
      REQUIRE(ReallyLongInt("-000").toString() == "0");
   }


   SECTION("Comparisons")
   {
      ReallyLongInt x(296596759);
      ReallyLongInt y(1693599469);

      //cout << x << endl;
      //cout << y << endl;

      CHECK_FALSE(x == y);
      CHECK(x < y);
      CHECK(x <= y);
      CHECK_FALSE(x > y);
      CHECK_FALSE(x >= y);
      CHECK(x != y);


      REQUIRE(x == ReallyLongInt(296596759));
      REQUIRE(y == ReallyLongInt(1693599469));
   }

   SECTION("Arithmetic"){
      ReallyLongInt x(296596759);
      ReallyLongInt y(1693599469);

      CHECK(x+y == ReallyLongInt(1693599469 + 296596759));
      CHECK(x+y == 1990196228);

      CHECK(x-y == ReallyLongInt(296596759 - 1693599469));
      CHECK(x-y == -1397002710);


      ReallyLongInt z = x*y;
      CHECK(z.toString() == "502316113549520971");
      //CHECK(x*y == 502688697073013071); // no way to check with a ull literal since the result is too large!


      CHECK(x/y == ReallyLongInt(296596759 / 1693599469));
      CHECK(x/y == 0); // integer division
      CHECK(z/x == y);

      // Reverse the order on these since y is bigger than x
      CHECK(y%x == ReallyLongInt(1693599469 % 296596759));
      CHECK(y%x == 1693599469 % 296596759); // probably won't pass
      ReallyLongInt z2 = y%x;
      CHECK(z2.toString() == "210615674");

      x += y;
      CHECK(x == ReallyLongInt(296596759 + 1693599469));
      x -= y;
      CHECK(x == ReallyLongInt(296596759));
      x *= y;
      CHECK(x.toString() == "502316113549520971");
      x /= y;
      CHECK(x == ReallyLongInt(296596759));

      ReallyLongInt x2(16);
      x %= x2;
      CHECK(x == 7);

      REQUIRE(x == ReallyLongInt(7));
      REQUIRE(y == ReallyLongInt(1693599469));
   }

   SECTION("Prefix and Suffix operators"){
      ReallyLongInt x(296596759);
      ReallyLongInt y(1693599469);

      CHECK(x++ == ReallyLongInt(296596759));
      CHECK(x == ReallyLongInt(296596760));
      CHECK(++x == ReallyLongInt(296596761));

      CHECK(y++ == ReallyLongInt(1693599469));
      CHECK(y == ReallyLongInt(1693599470));
      CHECK(++y == ReallyLongInt(1693599471));

   }
}



// BELOW Is some old testing code.  
// TODO: One day I will re-write all of it using CATCH tests like those above.  
//  But for now it's not causing any issues so I'll just leave it here.

/**
 * 
 * OLD PY CODE

if reallyLongIntCompiles:
    print('- ReallyLongInt.cpp did compile on its own. Now compiling with test program...\n')
    if subprocess.call(['g++', '-g', '-o', 'rlIntTest', 'rlIntTest.cpp', 'ReallyLongInt.o'], cwd=toGradeDir):
        print('- Spec mismatch: ReallyLongInt.o does not compile with test program. Please note the error and fix ReallyLongInt.cpp/hpp to make them compatible.\n')
    else:
        if not args.noskip:
            skip = input("Skip ReallyLongInt? (y for yes, <enter> for no, c for continue, q for quit) ")
        else:
            skip = ""
        if skip.lower() == "q":
            cleanup(gradingDir, toGradeDir)
            quit()
        elif skip.lower() != "y":
            if skip.lower() == "c":
                args.noskip = True
                
            opNames = ['default constructor', 'long long constructor', 'private constructor', 'string constructor', 'copy constructor', 'x=y', 'y=x++', 'y=++x', 'y=x--', 'y=--x', 'y=-x', 'toLongLong', 'x==y', 'x<y', 'x<=y', 'x>y', 'x>=y', 'x!=y', 'x+y', 'x-y', 'x*y', 'x/y', 'x%y', 'x+=y', 'x-=y', 'x*=y', 'x/=y', 'x%=y', 'absAdd', 'absSub', 'absMult', 'absDiv', 'absGreater']
            inputs = {}
            outputs = {}
            #default constructor
            inputs[opNames[len(inputs)]] = ['']
            outputs[opNames[len(outputs)]] = ['result: 0']
            #long long constructor
            inputs[opNames[len(inputs)]] = ['5', '-5', '12', '-12', '100000000000', '0']
            outputs[opNames[len(outputs)]] = ['result: 5', 'result: -5', 'result: 12', 'result: -12', 'result: 100000000000', 'result: 0']
            #private constructor
            inputs[opNames[len(inputs)]] = ['5', '-5', '12', '-12', '100000000000', '10000000000000000', '001', '010', '012', '000', '0', '-0']
            outputs[opNames[len(outputs)]] = ['result: 5', 'result: -5', 'result: 12', 'result: -12', 'result: 100000000000', 'result: 10000000000000000', 'result: 1', 'result: 10', 'result: 12', 'result: 0', 'result: 0', 'result: 0']
            #string constructor
            inputs[opNames[len(inputs)]] = ['5', '-5', '12', '-12', '100000000000', '10000000000000000', '001', '010', '012', '000', '0', '-0']
            outputs[opNames[len(outputs)]] = ['result: 5', 'result: -5', 'result: 12', 'result: -12', 'result: 100000000000', 'result: 10000000000000000', 'result: 1', 'result: 10', 'result: 12', 'result: 0', 'result: 0', 'result: 0']
            #copy constructor
            ins = ['12', '-12', '0']
            inputs[opNames[len(inputs)]] = ins
            outputs[opNames[len(outputs)]] = ['result: 12 after: 12', 'result: -12 after: -12', 'result: 0 after: 0']
            #x=y
            inputs[opNames[len(inputs)]] = ins
            outputs[opNames[len(outputs)]] = ['result: 12 after: 12', 'result: -12 after: -12', 'result: 0 after: 0']
            #y=x++
            inputs[opNames[len(inputs)]] = ins
            outputs[opNames[len(outputs)]] = ['result: 12 after: 13', 'result: -12 after: -11', 'result: 0 after: 1']
            #y=++x
            inputs[opNames[len(inputs)]] = ins
            outputs[opNames[len(outputs)]] = ['result: 13 after: 13', 'result: -11 after: -11', 'result: 1 after: 1']
            #y=x--
            inputs[opNames[len(inputs)]] = ins
            outputs[opNames[len(outputs)]] = ['result: 12 after: 11', 'result: -12 after: -13', 'result: 0 after: -1']
            #y=--x
            inputs[opNames[len(inputs)]] = ins
            outputs[opNames[len(outputs)]] = ['result: 11 after: 11', 'result: -13 after: -13', 'result: -1 after: -1']
            #y=-x
            inputs[opNames[len(inputs)]] = ins
            outputs[opNames[len(outputs)]] = ['result: -12 after: 12', 'result: 12 after: -12', 'result: 0 after: 0']
            #toLongLong
            inputs[opNames[len(inputs)]] = ['12', '-12', str(2**63), str(2**64 - 2), str(-(2**64 - 2))]
            outputs[opNames[len(outputs)]] = ['result: 12 after: 12', 'result: -12 after: -12', 'result: 0 after: '+str(2**63), 'result: '+str(2**63-2)+' after: '+str(2**64-2), 'result: '+str(-(2**63-2))+' after: '+str(-(2**64-2))]

            #comparison
            ins = ['-0 0', '0 -0', '-5 5', '5 -5', '5 10', '10 5', '5 55', '55 5', '54 55', '55 54', '55 55', '-55 -55', '67 78', '78 67', '212 122', '122 212']
            for op in [operator.eq, operator.lt, operator.le, operator.gt, operator.ge, operator.ne]:
                inputs[opNames[len(inputs)]] = ins
                outputs[opNames[len(outputs)]] = ['result: ' + str(int(op(int(ins[i].split()[0]), int(ins[i].split()[1])))) + ' x after: ' + str(int(ins[i].split()[0])) + ' y after: ' + str(int(ins[i].split()[1])) for i in range(len(ins))]

            #arithmetic
            ins = ['5 4', '-5 4', '5 -4', '-5 -4', '10 5', '-10 5', '10 -5', '-10 -5', '5 10', '-10 5', '5 -10', '-10 -5', '17 5', '-17 5', '17 -5', '-17 -5', '5 17', '-5 17', '5 -17', '-5 -17', '0 5', '0 -5', '99 99', '-99 99', '99 -99', '-99 -99', '-0 9', '118 9', '109 9', '100 9']
            for op in [operator.add, operator.sub, operator.mul, operator.truediv]:
                inputs[opNames[len(inputs)]] = ins
                outputs[opNames[len(outputs)]] = ['result: ' + str(int(op(int(ins[i].split()[0]), int(ins[i].split()[1])))) + ' x after: ' + str(int(ins[i].split()[0])) + ' y after: ' + str(int(ins[i].split()[1])) for i in range(len(ins))]
            inputs[opNames[len(inputs)]] = ins #%, but have to do it the C++ way
            outputs[opNames[len(outputs)]] = ['result: ' + str(int(ins[i].split()[0]) - (int(int(ins[i].split()[0]) / int(ins[i].split()[1])) * int(ins[i].split()[1]))) + ' x after: ' + str(int(ins[i].split()[0])) + ' y after: ' + str(int(ins[i].split()[1])) for i in range(len(ins))]

            #arithmetic and =
            for op in [operator.add, operator.sub, operator.mul, operator.truediv]:
                inputs[opNames[len(inputs)]] = ins
                outputs[opNames[len(outputs)]] = ['result: ' + str(int(op(int(ins[i].split()[0]), int(ins[i].split()[1])))) + ' x after: ' + str(int(op(int(ins[i].split()[0]), int(ins[i].split()[1])))) + ' y after: ' + str(int(ins[i].split()[1])) for i in range(len(ins))]
            inputs[opNames[len(inputs)]] = ins #%, but have to do it the C++ way
            outputs[opNames[len(outputs)]] = ['result: ' + str(int(ins[i].split()[0]) - (int(int(ins[i].split()[0]) / int(ins[i].split()[1])) * int(ins[i].split()[1]))) + ' x after: ' + str(int(ins[i].split()[0]) - (int(int(ins[i].split()[0]) / int(ins[i].split()[1])) * int(ins[i].split()[1]))) + ' y after: ' + str(int(ins[i].split()[1])) for i in range(len(ins))]

            #absolute arithmetic
            for op in [operator.add, operator.sub, operator.mul]:
                inputs[opNames[len(inputs)]] = ins
                outputs[opNames[len(outputs)]] = ["result: " + str(int(op(abs(int(ins[i].split()[0])), abs(int(ins[i].split()[1]))))) + ' x after: ' + str(int(ins[i].split()[0])) + ' y after: ' + str(int(ins[i].split()[1])) for i in range(len(ins))]
            inputs[opNames[len(inputs)]] = ins #// and %, but have to do it the C++ way
            outputs[opNames[len(outputs)]] = ["quotient: " + str(int(operator.truediv(abs(int(ins[i].split()[0])), abs(int(ins[i].split()[1]))))) + ' remainder: ' + str(abs(int(ins[i].split()[0])) - (int(abs(int(ins[i].split()[0])) / abs(int(ins[i].split()[1]))) * abs(int(ins[i].split()[1])))) + ' x after: ' + str(int(ins[i].split()[0])) + ' y after: ' + str(int(ins[i].split()[1])) for i in range(len(ins))]

            #absolute comparison
            ins = ['-0 0', '0 -0', '-5 5', '5 -5', '5 10', '10 5', '5 55', '55 5', '54 55', '55 54', '55 55', '212 122', '122 212']
            for op in [operator.gt]:
                inputs[opNames[len(inputs)]] = ins
                outputs[opNames[len(outputs)]] = ["result: " + str(int(op(abs(int(ins[i].split()[0])), abs(int(ins[i].split()[1]))))) + ' x after: ' + str(int(ins[i].split()[0])) + ' y after: ' + str(int(ins[i].split()[1])) for i in range(len(ins))]

            opOrder = ["default constructor", "long long constructor", "string constructor", "private constructor", "copy constructor", "x=y", "y=-x", "absGreater", "x>y", "x==y", "x!=y", "x>=y", "x<y", "x<=y", "absAdd", "absSub", "x+y", "x-y", "x+=y", "y=x++", "y=++x", "x-=y", "y=x--", "y=--x", "absMult", "x*y", "x*=y", "absDiv", "x/y", "x/=y", "x%y", "x%=y", "toLongLong"]
            skipTo = -1
            for i in range(len(opOrder)):
                op = opOrder[i]
                if skipTo > i:
                    print(str(i) + ") Skipping " + op)
                    skip = "y"
                elif not args.noskip:
                    skip = input(str(i) + ") Skip " + op + "? (y for yes, <enter> for no, c for continue, a number to skip to an operation, q for quit) ")
                else:
                    skip = ""
                    
                if skip.lower() == "q":
                    cleanup(gradingDir, toGradeDir)
                    quit()
                elif skip.isnumeric():
                    skipTo = int(skip)
                elif skip.lower() != "y":
                    if skip.lower() == "c":
                        args.noskip = True
                        
                    print('---Testing ' + op + '---\n')
                    problem = False
                    for j in range(len(inputs[op])):
                        test = subprocess.Popen(prefix + './rlIntTest "' + op + '" ' + inputs[op][j], stdout=subprocess.PIPE, stderr=subprocess.PIPE, cwd=toGradeDir, shell=True)
                        code = 0
                        try:
                            code = test.wait(timeout=tlimit)
                        except subprocess.TimeoutExpired:
                            print("- Timeout after " + str(tlimit) + " seconds on input " + inputs[op][j] + "\n")
                            test.kill()
                            test.wait()

                        if code != 0:
                            print('- Runtime issue on input ' + inputs[op][j] + '\n')
                            print(test.stderr.read().decode("utf-8"))
                            problem = True
                            if args.valgrind and not args.all:
                                cleanup(gradingDir, toGradeDir)
                                quit()                        

                        output = test.stdout.read().decode("utf-8")
                        if output != outputs[op][j]:
                            print("- Unexpected output on input " + inputs[op][j] + "\nStudent: " + output + "\nCorrect: " + outputs[op][j] + '\n')
                            problem = True
                    if problem and not args.all:
                        cleanup(gradingDir, toGradeDir)
                        quit()

*/

/** 
 * Old CPP code 
 * #include <iostream>
#include <cstdlib>
#include <map>

using namespace std;

#include "ReallyLongInt.h"

int main(int argc, char** argv)
{
   map<string, int> mode;
   mode["default constructor"] = 0;
   mode["long long constructor"] = 1;
   mode["private constructor"] = 4;
   mode["string constructor"] = 2;
   mode["copy constructor"] = 2;
   mode["x=y"] = 2;
   mode["y=x++"] = 2;
   mode["y=++x"] = 2;
   mode["y=x--"] = 2;
   mode["y=--x"] = 2;
   mode["y=-x"] = 2;
   mode["toLongLong"] = 2;
   mode["x==y"] = 3;
   mode["x<y"] = 3;
   mode["x<=y"] = 3;
   mode["x>y"] = 3;
   mode["x>=y"] = 3;
   mode["x!=y"] = 3;
   mode["x+y"] = 3;
   mode["x-y"] = 3;
   mode["x*y"] = 3;
   mode["x/y"] = 3;
   mode["x%y"] = 3;
   mode["x+=y"] = 3;
   mode["x-=y"] = 3;
   mode["x*=y"] = 3;
   mode["x/=y"] = 3;
   mode["x%=y"] = 3;
   mode["absAdd"] = 3;
   mode["absSub"] = 3;
   mode["absMult"] = 3;
   mode["absDiv"] = 3;
   mode["absGreater"] = 3;

   if(argc <= 1)
   {
      cout << "No operation specified." << endl;
      exit(1);
   }

   string op = argv[1];
   if(mode.find(op) == mode.end())
   {
      cout << "Operation " << op << " not recognized. Possibilities are: ";
      for(map<string, int>::iterator it = mode.begin(); it != mode.end(); it++)
      {
	 cout << it->first << " ";
      }
      cout << endl;
      exit(1);
   }
   
   if(mode[op] == 0) //constructor()
   {
      ReallyLongInt x;
      cout << "result: " << x;
   }
   else if(mode[op] == 1) //constructor(long long)
   {
      if(argc <= 2)
      {
	 cout << "1 operand required" << endl;
	 exit(1);
      }
      
      long long a = atoll(argv[2]);
      ReallyLongInt x(a);
      cout << "result: " << x;
   }
   else if(mode[op] == 4) //private constructor
   {
      if(argc < 1)
      {
	 cout << "1 operand required" << endl;
      }
      string s(argv[2]);
      int numDigits = s.size();
      bool isNeg = false;
      if(s[0] == '-')
      {
	 isNeg = true;
	 numDigits--;
      }
      unsigned* digits = new unsigned[numDigits];
      for(int i = 0; i < numDigits; i++)
      {
	 digits[i] = s[i + isNeg] - '0';
      }
      ReallyLongInt x(digits, numDigits, isNeg);
      cout << "result: " << x;
   }
   else if(mode[op] == 2) //single argument
   {
      if(argc <= 2)
      {
	 cout << "1 operand required" << endl;
	 exit(1);
      }

      ReallyLongInt x(argv[2]);
      if(op == "string constructor")
      {
	 cout << "result: " << x;
      }
      else if(op == "copy constructor")
      {
	 ReallyLongInt y(x);
	 cout << "result: " << y << " after: " << x;
      }
      else if(op == "x=y")
      {
	 ReallyLongInt y;
	 y = x;
	 x = x;
	 cout << "result: " << y << " after: " << x;
      }
      else if(op == "y=x++")
      {
	 ReallyLongInt y = x++;
	 cout << "result: " << y << " after: " << x;
      }
      else if(op == "y=++x")
      {
	 ReallyLongInt y = ++x;
	 cout << "result: " << y << " after: " << x;
      }
      else if(op == "y=x--")
      {
	 ReallyLongInt y = x--;
	 cout << "result: " << y << " after: " << x;
      }
      else if(op == "y=--x")
      {
	 ReallyLongInt y = --x;
	 cout << "result: " << y << " after: " << x;
      }
      else if(op == "y=-x")
      {
	 ReallyLongInt y = -x;
	 cout << "result: " << y << " after: " << x;
      }
      else if(op == "toLongLong")
      {
	 long long a = x.toLongLong();
	 cout << "result: " << a << " after: " << x;
      }
   }
   else //two arguments
   {
      if(argc <= 3)
      {
	 cout << "2 operands required" << endl;
	 exit(1);
      }
      
      ReallyLongInt x(argv[2]);
      ReallyLongInt y(argv[3]);

      if(op == "x==y")
      {
	 cout << "result: " << (x == y);
      }
      else if(op == "x<y")
      {
	 cout << "result: " << (x < y);
      }
      else if(op == "x<=y")
      {
	 cout << "result: " << (x <= y);
      }
      else if(op == "x>y")
      {
	 cout << "result: " << (x > y);
      }
      else if(op == "x>=y")
      {
	 cout << "result: " << (x >= y);
      }
      else if(op == "x!=y")
      {
	 cout << "result: " << (x != y);
      }
      else if(op == "x+y")
      {
	 cout << "result: " << (x + y);
      }
      else if(op == "x-y")
      {
	 cout << "result: " << (x - y);
      }
      else if(op == "x*y")
      {
	 cout << "result: " << (x * y);
      }
      else if(op == "x/y")
      {
	 cout << "result: " << (x/y);
      }
      else if(op == "x%y")
      {
	 cout << "result: " << (x%y);
      }
      else if(op == "x+=y")
      {
	 cout << "result: " << (x += y);	 
      }
      else if(op == "x-=y")
      {
	 cout << "result: " << (x -= y);
      }
      else if(op == "x*=y")
      {
	 cout << "result: " << (x *= y);	
      }
      else if(op == "x/=y")
      {
	 cout << "result: " << (x /= y);
      }
      else if(op == "x%=y")
      {
	 cout << "result: " << (x %= y);
      }
      else if(op == "absAdd")
      {
	 cout << "result: " << x.absAdd(y);
      }
      else if(op == "absSub")
      {
	 cout << "result: " << x.absSub(y);
      }
      else if(op == "absMult")
      {
	 cout << "result: " << x.absMult(y);
      }
      else if(op == "absDiv")
      {
	 ReallyLongInt q;
	 ReallyLongInt r;
	 x.absDiv(y, q, r);
	 cout << "quotient: " << q << " remainder: " << r;
      }
      else if(op == "absGreater")
      {
	 cout << "result: " << x.absGreater(y);
      }
      cout << " x after: " << x << " y after: " << y;
   }
}

*/