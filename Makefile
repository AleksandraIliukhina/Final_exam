all: fileio encrypt decrypt keygen

fileio: fileio-sample.cpp
	g++ fileio-sample.cpp -o fileio

encrypt: encrypt.cpp ReallyLongInt.cpp
	g++ encrypt.cpp ReallyLongInt.cpp -o encrypt

decrypt: decrypt.cpp ReallyLongInt.cpp
	g++ decrypt.cpp ReallyLongInt.cpp -o decrypt

keygen: keygen.cpp primegen.cpp ReallyLongInt.cpp
	g++ keygen.cpp primegen.cpp ReallyLongInt.cpp -o keygen

try: fileio
	./fileio output.txt

clean:
	rm -f fileio encrypt decrypt keygen
 
 .PHONY: all try clean