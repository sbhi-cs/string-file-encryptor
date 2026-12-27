#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <cstring>
#include <cctype>
#include <cstdint>
#include <format>
#include <vector>
#include <cstdio>

// PROTOTYPE DEFINITIONS:
// CAESAR CIPHER PROTOTYPES:
int parsecaesarshift(std::string);
std::string caesarstringencrypt(std::string inputstr, int caesarshift);
void caesarfileencrypt(std::ifstream &infile, std::ofstream &outfile, int caesarshift);

// VIGENERE CIPHER PROTOTYPES:
std::string vigenerestringencrypt(std::string inputstr, std::string vigenerekey, bool encryptmode, bool decryptmode);
void vigenerefileencrypt(std::ifstream &infile, std::ofstream &outfile, std::string vigenerekey, bool encryptmode, bool decryptmode);

// ATBASH CIPHER PROTOTYPES
std::string atbashstringencrypt(std::string inputstr);
void atbashfileencrypt(std::ifstream &infile, std::ofstream &outfile);

// A1Z26 CIPHER PROTOTYPES
void a1z26stringencrypt(std::string inputstr);
void a1z26stringdecrypt(std::string inputstr);

// XOR CIPHER PROTOTYPES
std::string parsexorkey(std::string xorkey);
void xorstringencrypt(std::string inputstr, std::string xorkey);
void xorstringdecrypt(std::string inputstr);
void xorfileencrypt(std::ifstream &infile, std::ofstream &outfile, std::string xorkey);

// BASE64 CIPHER PROTOTYPES
void base64stringencrypt(std::string inputstr);
void base64stringdecrypt(std::string inputstr);
void base64filencrypt(std::ifstream &infile, std::ofstream &outfile);
void base64filedecrypt(std::ifstream &infile, std::ofstream &outfile, std::string outputfile);

// RC4 CIPHER PROTOTYPES
std::array<unsigned char, 256> shuffledeck(std::array<unsigned char, 256> deck, std::string rc4key);
void rc4stringencrypt(std::string inputstr, std::array<unsigned char, 256> deck);
void rc4stringdecrypt(std::string inputstr, std::array<unsigned char, 256> deck);
void rc4fileencrypt(std::ifstream &infile, std::ofstream &outfile, std::array<unsigned char, 256> deck);

// ROT47 CIPHER PROTOTYPES
void rot47stringencrypt(std::string inputstr);

// END OF FUNCTION PROTOTYPES


// START OF MAIN FUNCTION

int main(int argc, char* argv[])
{
    std::string inputstr; // in case of string mode encrypt/decrypt
    std::string inputfile; // in case of a file mode encrypt/decrypt
    std::string outputfile;
    std::ifstream infile;
    std::ofstream outfile;
    int caesarshift = 0; // incase its a caesar cipher
    std::string vigenerekey;
    std::string rc4key;


    // following bools are for which algos to use
    // ENCRYPT OR DECRYPT (arg1)
    bool encryptmode = false;
    bool decryptmode = false;

    // FILE OR STRING (arg2)
    bool filemode = false;
    bool stringmode = false;

    // WHICH CIPHER (arg3)
    bool caesarmode = false;
    bool vigeneremode = false;
    bool atbashmode = false;
    bool a1z26mode = false;
    bool xormode = false;
    bool base64mode = false;
    bool rc4mode = false;
    bool rot47mode = false;

    if(argc != 4)
    { 
        // this is for the proper 3 command line argument stuffs
        std::cout << "This program takes 3 command line arguments\n";
        std::cout << "First one for mode (encrypt/decrypt)\nSecond one for item (file/string)\nThird one for cipher";
        return 1;
    }

    // for first argument: encrypt or decrypt
    if(strcmp(argv[1], "-e") == 0)
    {
        // if argument is encryption mode
        encryptmode = true;
    }
    else if(strcmp(argv[1], "-d") == 0)
    {
        // if argument is decryption mode
        decryptmode = true;
    }
    else
    {
        // if argument isnt proper input for this argument
        std::cout << "First command line argument should either be encrypt or decrypt (-e or -d)\n";
        return 2;
    }
    // END OF FIRST ARGUMENT CHECK

    // for second argument: file or string
    if(strcmp(argv[2], "-s") == 0)
    {
        stringmode = true;
    }
    else if(strcmp(argv[2], "-f") == 0)
    {
        filemode = true;
    }
    else
    {
        std::cout << "Second command line argument should either be string or file mode (-s or -f)\n";
        return 2;
    }
    // END OF SECOND ARGUMENT CHECK

    // for third argument: which cipher
    if(strcmp(argv[3], "-c") == 0)
    {
        caesarmode = true;
    }
    else if(strcmp(argv[3], "-v") == 0)
    {
        vigeneremode = true;
    }
    else if(strcmp(argv[3], "-at") == 0)
    {
        atbashmode = true;
    }
    else if(strcmp(argv[3], "-a1") == 0)
    {
        a1z26mode = true;
    }
    else if(strcmp(argv[3], "-x") == 0)
    {
        xormode = true;
    }
    else if(strcmp(argv[3], "-b64") == 0)
    {
        base64mode = true;
    }
    else if(strcmp(argv[3], "-rc4") == 0)
    {
        rc4mode = true;
    }
    else if(strcmp(argv[3], "-rot47") == 0)
    {
        rot47mode = true;
    }
    else
    {
        std::cout << "not a proper input for a cipher or maybe i just havent added yet\n";
        return 2;
    }
    // END OF THIRD ARGUMENT CHECK
    
    if(stringmode)
    {
        std::cout << "What's the text you want to encrypt/decrypt? ";
        std::getline(std::cin, inputstr); // get the string to encrypt or decrypt
        if(inputstr.length() == 0)
        {
            std::cout << "You must input something";
            return 6;
        }
    }
    else if(filemode)
    {
        std::cout << "What's the name of the file you want to encrypt/decrypt? ";
        std::cin >> inputfile;
        infile.open(inputfile, std::ios::binary);
        // gets the filename and opens a file

        if(!infile)
        {
            // end program if file doesnt exist
            std::cout << "File doesn't exist\n";
            return 4;
        }

        while(true)
        {
            // loops until output file name is different than input file name (usually first try)
            std::cout << "What do you want to name the output file? (do not include file extension) ";
            std::cin >> outputfile;
            // gets name of file to write into
            if(outputfile != inputfile)
            {
                // check if output file name is equal to input file
                break;
            }
            std::cout << "Output file name CANNOT be same as input file name\n";
        }

        std::string extension;
        bool append = false;
        for(int i = 0; i < inputfile.length(); i++)
        {
            if(inputfile[i] == '.')
            {
                append = true;
                extension = "";
            }

            if(append)
            {
                extension.push_back(inputfile[i]);
            }
        }

        outputfile += extension;

        outfile.open(outputfile, std::ios::binary);

        std::cin.ignore(1000, '\n'); // safety measure
    }


    // CAESAR CIPHER ENCYRYPTION/DECRYPTION
    if(caesarmode)
    {
        std::string tempshiftinput; // string that should hold the number but parse later

        if(encryptmode)
        {
            std::cout << "What's the caesar shift? ";
        }
        else if(decryptmode)
        {
            std::cout << "What's the shift you want to decode? (will negative the shift) ";
        }
        std::getline(std::cin, tempshiftinput); // get the shift



        if(tempshiftinput.length() == 0)
        {
            // if shift given is literally nothing
            std::cout << "Give a proper shift value";
            return 3;
        }

        bool isneg = false;

        for(int i = 0; i < tempshiftinput.length(); i++)
        {
            if(tempshiftinput[i] == '-')
            {
                if(isneg == true)
                {
                    std::cout << "Shift value must be a number, not a character";
                    return 3;
                }
                isneg = true;
            }
            else if(!std::isdigit(tempshiftinput[i]))
            {
                // if the given value isnt a digit
                std::cout << "Shift value must be a number, not a character";
                return 3;
            }
        }

        caesarshift = parsecaesarshift(tempshiftinput);

        if(decryptmode)
        {
            // if we decrypting
            caesarshift *= -1;
            // then negative the shift
            // since decrypting a shift of 7 means going back 7 so shift of -7
        }

        if(stringmode)
        {
            inputstr = caesarstringencrypt(inputstr, caesarshift);
            std::cout << inputstr;
        }
        else if(filemode)
        {
            caesarfileencrypt(infile, outfile, caesarshift);
        }
    }


    // VIGENERE CIPHER ENCRYPTION/DECRYPTION
    else if(vigeneremode)
    {
        std::string preparsekey;
        
        if(encryptmode)
        {
            std::cout << "What's the encryption key? ";
        }
        else if(decryptmode)
        {
            std::cout << "What's the decryption key? ";
        }
        std::cin >> preparsekey;
        
        for(int i = 0; i < preparsekey.length(); i++)
        {
            if(!std::isalpha(preparsekey[i]) && stringmode)
            {
                // this is only for strings it must be a word
                // otherwise in file mode its fine since itll just shift upto 255 anyways
                std::cout << "Key must be only letters, no special characters or numbers\n";
                return 3;
            }
            vigenerekey.push_back(preparsekey[i]);
        }
        
        if(vigenerekey.length() == 0)
        {
            std::cout << "Key must have a length\n";
            return 3;
        }

        if(stringmode)
        {
            std::string outputstr = vigenerestringencrypt(inputstr, vigenerekey, encryptmode, decryptmode);
            std::cout << outputstr << "\n";
        }

        else if(filemode)
        {
            vigenerefileencrypt(infile, outfile, vigenerekey, encryptmode, decryptmode);
        }
    }

    // ATBASH ENCRYPTION/DECRYPTION
    else if(atbashmode) // the funny thing about atbash cipher is that encrypting and decrypting is the same since it just mirrors
    {
        if(stringmode)
        {
            std::string outputstr = atbashstringencrypt(inputstr);
            std::cout << outputstr << "\n";
        }
        else if(filemode)
        {
            atbashfileencrypt(infile, outfile);
        }
    }

    // A1Z26 FILE ENCRYPTION/DECRYPTION NO FILES
    else if(a1z26mode)
    {
        if(stringmode)
        {
            if(encryptmode)
            {
                a1z26stringencrypt(inputstr);
            }
            else if(decryptmode)
            {
                a1z26stringdecrypt(inputstr);
            }
        }
        else if(filemode)
        {
            std::cout << "A1Z26 File Encryption isn't supported. Sorry :)\n";
        }
    }

    // XOR ENCRYPTION/DECRYPTION
    else if(xormode)
    {
        std::string xorkey;
        if(stringmode && !decryptmode)
        {
            xorkey = parsexorkey(xorkey);
        }

        if(stringmode)
        {
            if(encryptmode)
            {
                xorstringencrypt(inputstr, xorkey);
            }
            else if(decryptmode)
            {
                xorstringdecrypt(inputstr);
            }
        }
        else if(filemode)
        {
            xorfileencrypt(infile, outfile, xorkey);
        }
    }

    // BASE64 ENCRYPTION/DECRYPTION
    else if(base64mode)
    {
        if(stringmode)
        {
            if(encryptmode)
            {
                base64stringencrypt(inputstr);
            }
            else if(decryptmode)
            {
                base64stringdecrypt(inputstr);
            }
        }
        else if(filemode)
        {
            if(encryptmode)
            {
                base64filencrypt(infile, outfile);
            }
            else if(decryptmode)
            {
                base64filedecrypt(infile, outfile, outputfile);
            }
        }
    }

    // RC4 ENCRYPTION/DECRYPTION
    else if(rc4mode)
    {
        // rc4 is cool because its symmetric
        // idk if thats the actual word for a cipher that if you do the cipher on the text twice (with same key) itll just decrypt itself
        // but yea it does that :D
        std::cout << "What's the encryption/decryption key? ";
        std::getline(std::cin, rc4key);
        
        if(rc4key.length() < 1)
        {
            std::cout << "Inputted key must have a value";
            return 9;
        }
        if(stringmode)
        {
            // stringmode is gonna work the same way as xor where it outputs hex
            std::array <unsigned char, 256> deck;
            for(int i = 0; i < deck.size(); i++)
            {
                // initialize deck and give values from 0-255 (string edition)
                deck[i] = i;
            }

            // shuffle deck
            deck = shuffledeck(deck, rc4key);

            if(encryptmode)
            {
                // encrypt string
                rc4stringencrypt(inputstr, deck);
            }
            else if(decryptmode)
            {
                rc4stringdecrypt(inputstr, deck);
            }
        }            
        
        else if(filemode)
        {
            std::array<unsigned char, 256> deck;
            for(int i = 0; i < deck.size(); i++)
            {
                // initialize deck and give values from 0-255
                deck[i] = i;
            }

            // shuffle deck
            deck = shuffledeck(deck, rc4key);

            rc4fileencrypt(infile, outfile, deck);
        }
    }

    // ROT47 ENCRYPTION
    else if(rot47mode)
    {
        if(stringmode)
        {
            rot47stringencrypt(inputstr);
        }
        else if(filemode)
        {
            char byte;
            unsigned char byte1;
            while(infile.get(byte))
            {
                byte1 = byte;

                if(byte1 >= 33 && byte1 <= 127)
                {
                    byte1 += 47;
                    byte1 %= 256;
                    if(byte1 > 126)
                    {
                        // minus 33 and mod 94 to give it a value from 0-93
                        byte1 = ((byte1 - 33) % 94);
                        // then add 33 back to give it a readable ascii value (since 33 is the first readable ascii value taht isnt spacebar)
                        byte1 += 33;
                    }
                }

                byte = byte1;
                outfile.put(byte);
            }
        }
    }
    // IF NOT JUST JUST WRITE README AND GET TO 12HRS
    // BUT FIRST DEVLOG!!!


    if(filemode && !a1z26mode) // since a1z26 mode doesnt have a proper filemode yet
    {
        if(encryptmode)
        {
            std::cout << "File Encrypted\n";
        }
        else if(decryptmode)
        {
            std::cout << "File Decrypted\n";
        }
    }

    return 0;
    // RETURN CODES: 0 IS PROGRAM WENT THROUGH PROPERLY, 1 IS NOT RIGHT AMOUNT OF CLI ARGS, 2 IS IMPROPER CLI ARG (NOT A VALID ARG)
    // 3 IS CAESARSHIFT PARSING ERROR

    // NOTE FOR README: UTF-8 IS NON-COMPATIBLE
    // goddamn why is the c++ compiler so slow
}

int parsecaesarshift(std::string tempshiftinput)
{
    bool shiftsign = false;
    int caesarshift = 0;
    

        for(int i = 0; i < tempshiftinput.length(); i++)
        {
            if(tempshiftinput[i] == '-' && !shiftsign)
            {
                shiftsign = true;
            }

            if(isdigit(tempshiftinput[i]))
            {
                caesarshift *= 10;
                caesarshift += (int(tempshiftinput[i]) - '0');
            }
            // ALGO MULT BY 10 AND ADD INPUTED NUMBER TO GET THE CAESAR SHIFT MANUALLY
        }
        if(shiftsign)
        {
            caesarshift *= -1;
        }

    return caesarshift;
}

std::string caesarstringencrypt(std::string inputstr, int caesarshift)
{
    caesarshift %= 26; // so things dont get too out of hand and also it wraps after 26 anyways
    for(int i = 0; i < inputstr.length(); i++)
    {
        if(isupper(inputstr[i]))
        {
            // in case of capital letter
            inputstr[i] = ((inputstr[i] + caesarshift - 'A') % 26) + 'A';
            if(inputstr[i] < 'A')
            {
                inputstr[i] += 26;
            }
            else if(inputstr[i] > 'Z')
            {
                inputstr[i] -= 26;
            }
        }
        else if(islower(inputstr[i]))
        {
            // in case of lowercase
            inputstr[i] = ((inputstr[i] + caesarshift - 'a') % 26) + 'a';
            if(inputstr[i] < 'a')
            {
                // if its less than a so weird char
                // wrap it back around
                inputstr[i] += 26;
            }
            else if(inputstr[i] > 'z')
            {
                // if its more than z so other weird char
                // wrap it back arond
                inputstr[i] -= 26;
            }
        }
        // now fix edge cases and keep caps and special characters consistent in output
    }
    // this part will shift words when taken input yes
    // TOMORROW ABSTRACT THE STRING ENCRYPTION, AND DEVLOG !!!
    return inputstr;
}

void caesarfileencrypt(std::ifstream &infile, std::ofstream &outfile, int caesarshift)
{
    caesarshift %= 256;
    char byte;
        while(infile.get(byte))
        {
            byte = ((byte + 256 + caesarshift) % 256) - 256;
            outfile.put(byte);
        }
}

std::string vigenerestringencrypt(std::string inputstr, std::string vigenerekey, bool encryptmode, bool decryptmode)
{
    int keyindex = 0;
    bool upper;
    for(int i = 0; i < inputstr.length(); i++)
        {
            // to get letter value from 0-25 (a=0 z=25)
            if(std::isupper(inputstr[i]))
            {
                inputstr[i] -= 'A';
                upper = true;
            }
            else if(std::islower(inputstr[i]))
            {
                inputstr[i] -= 'a';
                upper = false;
            }

            // only encrypt if its an alphabetic value, no symbols or numbers
            else if(!std::isalpha(inputstr[i]))
            {
                continue;
            }

            // encryption function (add if encrypting, minus if decrypting)
            if(encryptmode)
            {
                inputstr[i] += (toupper(vigenerekey[keyindex]) - 'A');
            }
            else if(decryptmode)
            {
                inputstr[i] -= (toupper(vigenerekey[keyindex]) - 'A');
            }

            // part below for text wrapping
            if(inputstr[i] < 0)
            {
                inputstr[i] += 26;
            }
            else if(inputstr[i] > 25)
            {
                inputstr[i] -= 26;
            }

            inputstr[i] += 'A'; //  bring it back to letter value (capital)

            if(!upper)
            {
                // if its not a capital then make it lowercase (+32 makes it lowercase)
                inputstr[i] += 32;
            }
            
            // cycle through the keyword, and reset it if its more than the length of the keyword
            keyindex++;
            if(keyindex >= vigenerekey.length())
            {
                keyindex = 0;
            }
        }
    return inputstr;
}

void vigenerefileencrypt(std::ifstream &infile, std::ofstream &outfile, std::string vigenerekey, bool encryptmode, bool decryptmode)
{
    int keyindex = 0;
    char byte;
    unsigned char byte1;

            while(infile.get(byte))
            {
                byte1 = byte;

                if(encryptmode)
                {
                    byte1 = (byte+vigenerekey[keyindex]) % 256;
                }
                else if(decryptmode)
                {
                    byte1 = ((byte - vigenerekey[keyindex])+256) % 256;
                }

                byte = byte1;
                
                outfile.put(byte);

                keyindex++;
                if(keyindex >= vigenerekey.length())
                {
                    keyindex = 0;
                }
            }
}

std::string atbashstringencrypt(std::string inputstr)
{
            for(int i = 0; i < inputstr.length(); i++)
            {
                bool upper;
                
                if(!isalpha(inputstr[i]))
                {
                    continue;
                }
                else if(isupper(inputstr[i]))
                {
                    inputstr[i] -= 'A'; // a becomes 0, z becomes 25, everything else middle
                    upper = true;
                }
                else if(islower(inputstr[i]))
                {
                    inputstr[i] -= 'a';
                    upper = false;
                }

                inputstr[i] = 25-inputstr[i];

                inputstr[i] += 'A';
                if(!upper)
                {
                    inputstr[i] += 32;
                }
            }
    return inputstr;
}

void atbashfileencrypt(std::ifstream &infile, std::ofstream &outfile)
{
    char byte;
    unsigned char byte1;
    while(infile.get(byte))
    {
        byte1 = (int(byte)+256) % 256; // give byte1 the value of byte for the actual operations
        byte1 = 255-byte1; // atbash
        byte = byte1; // give back to normal char
        outfile.put(byte); // put in output file
    }
}

void a1z26stringencrypt(std::string inputstr)
{
    bool iterated = false;
    for(int i = 0; i < inputstr.length(); i++)
    {   
        if(!isalpha(inputstr[i]))
        {
            continue;
        }

        if(iterated)
        {
            std::cout << "-"; // hyphen represents a new char
        }
        iterated = true;

        if(isupper(inputstr[i]))
        {
            inputstr[i] -= 'A';
        }
        else if(islower(inputstr[i]))
        {
            inputstr[i] -= 'a';
        }

        inputstr[i]++; // so it becomes a1z26 and not a0z25 (off by 1)
        std::cout << int(inputstr[i]);
    }
    std::cout << "\n"; // to keep it clean
}

void a1z26stringdecrypt(std::string inputstr)
{
    std::string outputstr;
    int charval = 0;
    for(int i = 0; i < inputstr.length() + 1; i++)
    {
        bool hyphen = false;
    
        if(i == inputstr.length())
        {
            outputstr.push_back(char(charval + 'a' - 1));
            break;
        }

        if(!isdigit(inputstr[i]))
        {
            if(inputstr[i] == '-')
            {
                hyphen = true;
            }
            else
            {
                std::cout << "Unfortunately the A1Z26 Cipher Decryptor doesn't support characters that aren't digits or hyphens. Sorry :)" << std::endl;
                std::exit(1);
            }
        }

        if(hyphen)
        {
            outputstr.push_back(char(charval + 'a' -1));
            charval = 0;
            continue;
        }

        charval *= 10;
        charval += (inputstr[i] - '0');
        if(charval < 1 || charval > 26)
        {
            std::cout << "Inputted number must be from 1-26" << std::endl;
            std::exit(1);
        }
    }
    std::cout << outputstr << "\n";
}

std::string parsexorkey(std::string xorkey)
{
    std::cout << "What's the XOR key? ";
    std::getline(std::cin, xorkey);
    // this works for string and file since it dosent have to be strictly alphabetical :D
        

    if(xorkey.length() < 1)
    {
        std::cout << "You must actually input something for the key, don't keep it empty.\n";
        std::exit(1);
    }

    return xorkey;
}

void xorstringencrypt(std::string inputstr, std::string xorkey)
{
    int keyindex = 0; // to loop over the xorkey
    unsigned char byte; // to store the current char

    for(int i = 0; i < inputstr.length(); i++) // loops over all chars in the input string
    {
        byte = inputstr[i] ^ xorkey[keyindex]; // does the xor encryption
        std::cout << std::format("{:#04x}", byte) << " "; // prints out the encrypted char AS A HEX VALUE not as the actual char since that would be weird
    
        keyindex++;
        if(keyindex >= xorkey.length())
        {
            keyindex = 0;
        }
    }
}

void xorstringdecrypt(std::string inputstr)
{
    std::string xorkey;
    std::vector<int> hexvalues;
    for(int i = 0; i < inputstr.length(); i+=5)
    {
        int hexdec = 0;
        if(inputstr[i] == '0' && std::tolower(inputstr[i+1]) == 'x' && std::isxdigit(inputstr[i+2]) && std::isxdigit(inputstr[i+3]) && (inputstr[i+4] == ' ' || i+4 <= inputstr.length()))
        {
            // checks exactly if its proper syntax for the inputs for hex
                        
            for(int j = 0; j < 2; j++) // we have the this to loop twice, once for the 10s of hex and once for the 2s
            {
                if(std::isdigit(inputstr[i+2+j]))
                {
                    hexdec *= 16; // mult by 16 since we converting from hex
                    hexdec += (inputstr[i+2+j] - '0');
                }
                else
                {
                    hexdec *= 16;
                    hexdec += (tolower(inputstr[i+2+j]) - 'a' + 10); // turns into hex value from alphabet
                }
            }
            hexvalues.push_back(hexdec);
        }
        else
        {
            std::cout << "Decryption of XOR cipher must be in a hex format starting with '0x', and each separated with a space \n";
            std::cout << "Digits must also be 2 digits, so unfortunately no inputs like '0x3\n";
            std::cout << "For example: '0x00 0x52 0x1a' would all be valid\n";
            std::cout << "Program Terminating: Please run the program again with proper syntax\n";
            std::exit(1);
        }
        // add 4 or 5 (i dont remember) to go to next hex group thingy
    }
    xorkey = parsexorkey(xorkey);
    int keyindex = 0;
    for(size_t i = 0; i < hexvalues.size(); i++)
    {
        hexvalues[i] ^= xorkey[keyindex];
        std::cout << char(hexvalues[i]);
                    
        keyindex++;
        if(keyindex >= xorkey.length())
        {
            keyindex = 0;
        }
    }
    std::cout << "\n";
}

void xorfileencrypt(std::ifstream &infile, std::ofstream &outfile, std::string xorkey)
{
    int keyindex = 0; // so it loops around the key like vigenere
    char byte; // to get bytes
    unsigned char byte1; // to actually work with the bytes and its value
    while(infile.get(byte))
    {
        byte1 = byte; // transfer to unsigned char just incase (cuz negative values n stuff)
        byte1 ^= xorkey[keyindex]; // actual xor operation for encryption
        byte = byte1; // cast back to normal char
        outfile.put(byte); // put char in the outfile

        keyindex++; // increment keyindex so it goes to next char
        if(keyindex >= xorkey.length())
        {
            keyindex = 0; // reset keyindex if it becomes longer than the length of xorkey
        }
    }
}

void base64stringencrypt(std::string inputstr)
{
    uint32_t buffer = 0;
    unsigned char byte = 0;
    char outputval = 0;
    int excesscount = 0;
    for(int i = 0; i < inputstr.length(); i+=3)
    {
        for(int j = 0; j < 3; j++)
        {
            buffer <<= 8; // shift buffer by 8 to make space for the next 8 guys
            if(i+j >= inputstr.length()) // in case it tries to read a character that doesnt exist
            {
                excesscount++; // will be used in base64 conversion
                byte = 0;
            }
            else
            {
                byte = inputstr[i+j]; // cast the current char into the unsigned char
            }
            buffer += byte; // add unsigned char to buffer
        }

        buffer <<= 8; // to get everything at the left

        for(int j = 0; j < 4; j++)
        {
            if((excesscount == 2 && j == 2) || (excesscount == 1 && j == 3)) // end program if its trying to print excess characters
            {
                break;
            }
            outputval = (buffer >> 26); // this gets the remaining 6 bits which is all we need for base64 conversion
            if(outputval >= 0 && outputval <= 25) // for uppercase characters (base64 0-25)
            {
                outputval += 'A';
            }
            else if(outputval >= 26 && outputval <= 51) // for lowercase characters (base64 26-51)
            {
                outputval -= 26;
                outputval += 'a';
            }
            else if(outputval >= 52 && outputval <= 61) // for digits (base64 52-61)
            {
                outputval -= 52;
                outputval += '0';
            }
            else if(outputval == 62) // for plus sign (base64 62)
            {
                outputval = '+';
            }
            else if(outputval == 63) // for slash (base64 63)
            {
                outputval = '/';
            }

            std::cout << outputval; // output base64 value
            buffer <<= 6; // to get the next 6 bytes to convert to base64 (pushes next 6 to the end)
        }
    }

    // output number of equal signs based on how many excess characters there are (original divisible by 3 or no)
    if(excesscount == 2) // 2 excess characters
    {
        std::cout << "==";
    }
    else if(excesscount == 1) // 1 excess character
    {
        std::cout << "=";
    }
    std::cout << "\n";
}

void base64stringdecrypt(std::string inputstr)
{
    uint32_t buffer = 0;
    unsigned char byte = 0;
    int excesscount = 0;
    char outputval;
    std::string outputstring = "";
    for(int i = 0; i < inputstr.length(); i+=4)
    {
        for(int j = 0; j < 4; j++) // get (upto) 4 base64 chars
        {
            buffer <<= 6; // makes space for next 6 bits to take next base64

            if(i+j >= inputstr.length() || inputstr[i+j] == '=') // incase theres no more inputs to read
            {
                excesscount++;
                byte = 0;
            }

            // CONVERSION OF INPUT CHARACTER TO BASE64
            else if(inputstr[i+j] >= 'A' && inputstr[i+j] <= 'Z') // incase of uppercase
            {
                byte = inputstr[i+j] - 'A';
            }
            else if(inputstr[i+j] >= 'a' && inputstr[i+j] <= 'z') // incase of lowercase
            {
                byte = inputstr[i+j] - 'a';
                byte += 26;
            }
            else if(inputstr[i+j] >= '0' && inputstr[i+j] <= '9') // incase of digit
            {
                byte = inputstr[i+j] - '0';
                byte += 52;
            }
            else if(inputstr[i+j] == '+' || inputstr[i+j] == '-') // the '-' is for url-safe base64
            {
                byte = 62;
            }
            else if(inputstr[i+j] == '/' || inputstr[i+j] == '_') // the '_' is for url-safe base64
            {
                byte = 63;
            }
            else
            {
                std::cout << "Your input must be a valid base64 encoded text\n";
                std::exit(1);
            }
            buffer |= byte; // gets the bytes onto the buffer
        }
        buffer <<= 8; // to get bytes to the left side

        for(int j = 0; j < 3; j++)
        {
            outputval = (buffer >> 24);
            if((excesscount == 1 && j == 2) || (excesscount == 2 && j == 1))
            {
                break;
            }
            outputstring.push_back(char(outputval));
            buffer <<= 8;
        }
    }
    std::cout << outputstring << "\n";
}

void base64filencrypt(std::ifstream &infile, std::ofstream &outfile)
{
    while(infile.peek() != EOF) // while the next byte isnt the end of the file
    {
        char byte;
        unsigned char byte1;
        uint32_t buffer = 0;
        int excessvalues = 0;
        char outputval;
        for(int i = 0; i < 3; i++) // read 3 bytes
        {
            if(infile.get(byte))
            {
                buffer <<= 8;
                byte1 = byte;
                buffer |= byte1; // pack byte (current input) into the uint32_t
            }
            else if(i == 1)
            {
                excessvalues = 2; // add two equal signs
                break;
            }
            else if(i == 2)
            {
                excessvalues = 1; // add one equal sign
                break;
            }
        }

        buffer <<= (8 + (8*excessvalues));

        for(int i = 0; i < 4; i++)
        {
            outputval = (buffer >> 26); // get the 6 bytes to read
                    
           if((excessvalues == 2 && i == 2) || (excessvalues == 1 && i == 3)) // incase there are any needed equal signs
            {
                outputval = '=';
                excessvalues--;
            }
            else if(outputval >= 0 && outputval <= 25) // for uppercase characters (base64 0-25)
            {
                outputval += 'A';
            }
            else if(outputval >= 26 && outputval <= 51) // for lowercase characters (base64 26-51)
            {
                outputval -= 26;
                outputval += 'a';
            }
            else if(outputval >= 52 && outputval <= 61) // for digits (base64 52-61)
            {
                outputval -= 52;
                outputval += '0';
            }
            else if(outputval == 62) // for plus sign (base64 62)
            {
                outputval = '+';
            }
            else if(outputval == 63) // for slash (base64 63)
            {
                outputval = '/';
            }

            outfile.put(outputval);
            buffer <<= 6;
        }
    }
}

void base64filedecrypt(std::ifstream &infile, std::ofstream &outfile, std::string outputfile)
{
    uint32_t buffer = 0;
    char byte;
    unsigned char byte1;
    int excesscount = 0;
    char outputval;
    while(infile.peek() != EOF)
    {
        for(int i = 0; i < 4; i++) // get the inputs in things of 6-bits
        {
            if(infile.get(byte))
            {
                buffer <<= 6; // makes space for next 6 bits to take next base64

                if(byte == '=') // incase theres no more inputs to read
                {
                    excesscount++;
                    byte1 = 0; // delete this and add break?
                }

                // CONVERSION OF INPUT CHARACTER TO BASE64
                else if(byte >= 'A' && byte <= 'Z') // incase of uppercase
                {
                    byte1 = byte - 'A';
                }
                else if(byte >= 'a' && byte <= 'z') // incase of lowercase
                {
                    byte1 = byte - 'a';
                    byte1 += 26;
                }
                else if(byte >= '0' && byte <= '9') // incase of digit
                {
                    byte1 = byte - '0';
                    byte1 += 52;
                }
                else if(byte == '+' || byte == '-') // the '-' is for url-safe base64
                {
                    byte1 = 62;
                }
                else if(byte == '/' || byte == '_') // the '_' is for url-safe base64
                {
                    byte1 = 63;
                }
                else
                {
                    outfile.close();
                    std::filesystem::remove(outputfile);
                    std::cout << "Your input must be a valid base64 encoded file\n";
                    std::exit(1);
                }
                buffer |= byte1; // gets the bytes onto the buffer
            }
        }

        buffer <<= 8; // to get bytes to the left side
                
        for(int i = 0; i < 3; i++)
        {
            outputval = (buffer >> 24);
            if((excesscount == 1 && i == 2) || (excesscount == 2 && i == 1))
            {
                break;
            }
            outfile.put(outputval);
            buffer <<= 8;
        }
    } 
}

std::array<unsigned char, 256> shuffledeck(std::array<unsigned char, 256> deck, std::string rc4key)
{
    int swapval = 0;
    for(int i = 0; i < 256; i++) // shuffles the "deck" of numbers
    {
        int tempval;
        unsigned char keyval;
        keyval = rc4key[i % rc4key.length()];
        // pseudo-random number: swapval + current deck value + current keyval char
        // all mod 256 to stay in bound
        swapval = (swapval + deck[i] + keyval) % 256; // i think this works?

        // swap deck[i] with deck[swapval]
        tempval = deck[i];
        deck[i] = deck[swapval];
        deck[swapval] = tempval;
    }

    return deck; // return the value so it can update in the code itself
}

void rc4stringencrypt(std::string inputstr, std::array<unsigned char, 256> deck)
{
    int oneval = 0;
    int otherval = 0;
    for(int i = 0; i < inputstr.length(); i++)
    {
        oneval = (i+1) % 256;
        otherval = (deck[oneval] + otherval) % 256;
        
        // swap the values
        int tempval = deck[oneval];
        deck[oneval] = deck[otherval];
        deck[otherval] = tempval;

        // get the xorval and xor the inputval to turn it into the outputval
        int xorval = (deck[oneval] + deck[otherval]) % 256;
                
        unsigned char hexdec = (inputstr[i] ^ xorval);
        std::cout << std::format("{:#04x}", hexdec) << " "; // prints out the encrypted char AS A HEX VALUE not as the actual char since that would be weird
    }
}

void rc4stringdecrypt(std::string inputstr, std::array<unsigned char, 256> deck)
{
    std::string hexvalues;
    int hexdec = 0;
    for(int i = 0; i < inputstr.length(); i+=5) // to get all the inputs and check they hex
    {
        if(inputstr[i] == '0' && std::tolower(inputstr[i+1]) == 'x' && std::isxdigit(inputstr[i+2]) && std::isxdigit(inputstr[i+3]) && (inputstr[i+4] == ' ' || i+4 <= inputstr.length()))
        {
            // checks exactly if its proper syntax for the inputs for hex
                    
            for(int j = 0; j < 2; j++) // we have the this to loop twice, once for the 10s of hex and once for the 2s
            {
                if(std::isdigit(inputstr[i+2+j]))
                {
                    hexdec *= 16; // mult by 16 since we converting from hex
                    hexdec += (inputstr[i+2+j] - '0');
                }
                else
                {
                    hexdec *= 16;
                    hexdec += (tolower(inputstr[i+2+j]) - 'a' + 10); // turns into hex value from alphabet
                }
            }
            hexvalues.push_back(hexdec);
            hexdec = 0;
        }
        else
        {
            std::cout << "Decryption of RC4 cipher must be in a hex format starting with '0x', and each separated with a space \n";
            std::cout << "Digits must also be 2 digits, so unfortunately no inputs like '0x3\n";
            std::cout << "For example: '0x00 0x52 0x1a' would all be valid\n";
            std::cout << "Program Terminating: Please run the program again with proper syntax\n";
            std::exit(1);
        }
    }
    int oneval = 0;
    int otherval = 0;
    for(int i = 0; i < hexvalues.length(); i++)
    {
        oneval = (i+1) % 256;
        otherval = (deck[oneval] + otherval) % 256;
    
        // swap the values
        int tempval = deck[oneval];
        deck[oneval] = deck[otherval];
        deck[otherval] = tempval;

        // get the xorval and xor the inputval to turn it into the outputval
        int xorval = (deck[oneval] + deck[otherval]) % 256;
        
        unsigned char hexdec1 = (hexvalues[i] ^ xorval);
        std::cout << char(hexdec1);
    }
    std::cout << "\n";
}

void rc4fileencrypt(std::ifstream &infile, std::ofstream &outfile, std::array<unsigned char, 256> deck)
{
    char byte;
    unsigned char byte1;
    int i = 0;
    int otherval = 0;
    while(infile.get(byte))
    {   // im tryna write this myself based on logic ts painful as hell i do not understand this cipher
        byte1 = byte; // make it an unsigned char
        i = (i+1) % 256;
        otherval = (deck[i] + otherval) % 256;
        
        // swap the values
        int tempval = deck[i];
        deck[i] = deck[otherval];
        deck[otherval] = tempval;

        // get the xorval and xor the inputval to turn it into the outputval
        int xorval = (deck[i] + deck[otherval]) % 256;
        byte1 ^= xorval;

        // put the outputval back into a char and write it to the outputfile
        byte = byte1;
        outfile.put(byte);
    }
}

void rot47stringencrypt(std::string inputstr)
{
    unsigned char mutater;
    std::string outputstr = "";
    for(int i = 0; i < inputstr.length(); i++)
    {
        if(inputstr[i] == ' ') // if its a spacebar jst keep it same
        {
            outputstr.push_back(' ');
            continue; // and go to next char
        }
        mutater = inputstr[i];
        // we first add 47 because thats what the cipher does
        mutater += 47;
                
        if(mutater > 126) // 126 is the last readable ASCII value
        {
            // minus 33 and mod 94 to give it a value from 0-93
            mutater = ((mutater - 33) % 94);
            // then add 33 back to give it a readable ascii value (since 33 is the first readable ascii value taht isnt spacebar)
            mutater += 33;
        }
                
        outputstr.push_back(mutater);
        // shift each guy 47 letters and wrap if its too far
    }
    std::cout << outputstr << "\n";
}