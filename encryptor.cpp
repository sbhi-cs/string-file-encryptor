#include <iostream>

int main(int argc, char* argv[])
{
    // following bools are for which algos to use
    bool encryptmode = false;
    bool decryptmode = false;
    bool filemode = false;
    bool stringmode = false;
    bool caesarmode = false;

    // WHAT TO DO:
    // IMPLEMENT CAESAR CIPHER FOR STRINGS, THEN IMPLEMENT FOR FILE
    // MAYBE AFTER IMPLEMENT XOR BECAUSE I THINK THATS SOMETHING RIGHT?
    // ADD MORE AND MORE CIPHERS UNTIL REACH 10 HOURS
    std::cout << argc << "\n";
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
        std::cout << "giv proper input\n";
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
        std::cout << "giv proper input (cliarg2 edition)\n";
        return 2;
    }
    // END OF SECOND ARGUMENT CHECK

    // for third argument: which cipher
    if(strcmp(argv[3], "-c") == 0)
    {
        caesarmode = true;
    }
    else
    {
        std::cout << "not a proper input for a cipher or maybe i just havent added yet\n";
        return 2;
    }
    // END OF THIRD ARGUMENT CHECK

    if(encryptmode)
    {
        std::cout << "encrypt\n";
    }
    if(decryptmode)
    {
        std::cout << "decrypt\n";
    }
    if(stringmode)
    {
        std::cout << "string\n";
    }
    if(filemode)
    {
        std::cout << "file\n";
    }
    if(caesarmode)
    {
        std::cout << "caesar\n";
    }

    return 0;
    // RETURN CODES: 0 IS PROGRAM WENT THROUGH PROPERLY, 1 IS NOT RIGHT AMOUNT OF CLI ARGS, 2 IS IMPROPER CLI ARG (NOT A VALID ARG)
}