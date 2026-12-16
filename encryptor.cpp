#include <iostream>
#include <string>
#include <cstring>
#include <cctype>

int parsecaesarshift(std::string);

int main(int argc, char* argv[])
{
    std::string inputstr; // in case of string mode encrypt
    int caesarshift = 0; // incase its a caesar cipher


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

    // THIS PART IS JUST FOR DEBUGGING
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
    // END OF DEBUG OUTPUT
    
    if(stringmode)
    {
        std::cout << "What's the text you want to encrypt/decrypt? ";
        std::getline(std::cin, inputstr);
    }
    if(caesarmode)
    {
        std::string tempshiftinput;

        std::cout << "What's the caesar shift? ";
        std::getline(std::cin, tempshiftinput);

        if(tempshiftinput.length() == 0)
        {
            std::cout << "Give a proper shift value";
            return 3;
        }

        for(int i = 0; i < tempshiftinput.length(); i++)
        {
            if(!std::isdigit(tempshiftinput[i]))
            {
                std::cout << "Shift value must be a number, not a character";
                return 3;
            }
        }

        caesarshift = parsecaesarshift(tempshiftinput);

        if(stringmode)
        {
            caesarshift %= 26; // so things dont get too out of hand and also it wraps after 26 anyways
            for(int i = 0; i < inputstr.length(); i++)
            {
                if(isupper(inputstr[i]))
                {
                    inputstr[i] = ((inputstr[i] + caesarshift - 'A') % 26) + 'A';
                }
                else if(islower(inputstr[i]))
                {
                    inputstr[i] = ((inputstr[i] + caesarshift - 'a') % 26) + 'a';
                }
                // now fix edge cases and keep caps and special characters consistent in output
            }
            // this part will shift words when taken input yes
            std::cout << inputstr;
        }
    }

    return 0;
    // RETURN CODES: 0 IS PROGRAM WENT THROUGH PROPERLY, 1 IS NOT RIGHT AMOUNT OF CLI ARGS, 2 IS IMPROPER CLI ARG (NOT A VALID ARG)
    // 3 IS CAESARSHIFT PARSING ERROR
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