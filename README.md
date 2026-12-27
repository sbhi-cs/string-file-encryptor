# String and File Encryptor/Decryptor!!

## What does this program do?
* This program encrypts and decrypts strings and files
* It takes 3 command line arguments:
    * CLI Argument 1 chooses between encryption or decryption:
        * Inputting "-e" puts the program on **encryption** mode
        * Inputting "-d" puts the program on **decryption** mode
        * Anything else isn't valid
    * CLI Argument 2 chooses between string or file mode:
        * Inputting "-s" puts the program on **string** mode
        * Inputting "-f" puts the program on **file** mode
        * Anything else isn't valid
    * CLI Argument 3 chooses which cipher to use (4 ciphers implemented so far):
        * Inputting "-c" makes the program use the Caesar Cipher
        * Inputing "-v" makes the program use the Vigenere Cipher
        * Inputting "-at" makes the program use the Atbash Cipher
        * Inputting "-a1" makes the program use the A1Z26 Cipher
        * Inputting "-x" makes the program use the XOR Cipher
        * Inputting "-b64" makes the program encode and decode in Base64
        * Inputting "-rc4" makes the program use the RC4 Cipher
        * Inputting "-rot47" makes the program use the ROT47 Cipher
        * So far there aren't any other ciphers implemented, so any other input is invalid
* For example: running the program as "./encryptor -e -f -v" means the program will **encrypt** (-e), a **file** (-f) with the **vigenere cipher** (-v)
### THIS ALSO MEANS YOU MUST RUN THIS FROM THE TERMINAL, **NOT** AS AN EXECUTABLE YOU CAN DOUBLE CLICK IN FILE EXPLORER

## What do these ciphers do?
* Let's start with the Caesar Cipher:
    * This cipher shifts every letter (or byte if its a file) by a number known as the "shift"
    * For example, if the inputted text is "hi" and the shift is 7:
        * h shifted 7 (7 letters after h) -> o, i shifted 7 -> p
        * The final output would then be "op"
    * If the value goes over, so you are trying to shift z, it will just wrap back
    * For example, if you are shifting 'z' by 1, there aren't any letters after 'z' so it wraps back to 'a'
    * The same logic is used for byteshift caesar, which is the same thing but for files, and therefore wraps after byte value 255 instead of the letter 'z' (25)
    * It's a simple cipher and is quite easy to brute force
* Next, the Vigenere Cipher:
    * This cipher sort of works like the Caesar Cipher, but its a bit stronger
    * Instead of taking a shift, it takes a keyword, such as "hi"
    * It then turns this into a numerical value, where a=0 and z=25
        * In our keyword: "hi", h becomes 7, and i becomes 8
    * It then works exactly like a caesar cipher, but it cycles through the values of the keyword
    * If we tried to encrypt the word "Hello" with our keyword "hi" (7,8):
        * H shifted 7 (val of h) -> O
        * e shifted 8 (val of i) -> m
        * l shifted 7 (val of h) -> s
        * l shifted 8 (val of i) -> t
        * o shifted 7 (val of h) -> v
        * Our final encrypted value would be: "Omstv"
    * The same text wrapping rules with the Caesar Cipher occur here
    * So 'z' shifted by 1 would go back to 'a'
    * As for files, it works the exact same but with the limit being byte value 255 instead of 'z' (25)
    * This cipher is much more difficult to brute force, but it's still possible to crack
* Now the Atbash Cipher:
    * This cipher simply "mirrors" the letter that's inputted
    * For example: a would become z, b->y, c->x, d->w, etc..
    * It's a really simple cipher, and encryption and decryption does the same thing (so the first argument is basically redundant here)
    * It's also quite weak, and very easy to crack
* Now the A1Z26 Cipher:
    * This cipher is probably the simplest (and worst) of them all
    * It converts each character to a value from 1-26, where a=1, z=26, and everything else is in between
    * Characters are separated with a hyphen (in this program)
    * For example: "abcde" would be encoded as "1-2-3-4-5"
    * This cipher doesn't really work that well and can be spotted very easily, I just added it for fun :D
    * Note for the program: This cipher doesn't work as a file encryptor (for obvious reasons)
    * Another note for the program: non alphabetic characters (including spaces) don't work here, its just a bunch of lowercase letters that will be outputted when decrypting
* Now the XOR Cipher:
    * First, it takes in a keyword, just like the Vigenere Cipher
    * Then, it performs the XOR operator on each inputted character/byte with a keyword letter, and it loops around the keyword letter
        * XOR is a Bitwise operator, meaning it operates on computer bits (0s and 1s)
        * It takes two inputted bits, and only outputs 1 when both inputs are different
        * For example:
            * Inputs: [0, 0]. Output: 0 (inputs are the same)
            * Inputs: [0, 1]. Output: 1 (inputs are different)
            * Inputs: [1, 0]. Output: 1 (inputs are different)
            * Inputs: [1, 1]. Output: 0 (inputs are the same)
        * The XOR operator runs this on each bit of the inputted character with each bit of the current keyword character
    * This cipher is just like the Vigenere Cipher, but on a bitwise level
    * This means it's just as strong as the Vigenere Cipher, though it's occasionally used as a part of certain modern ciphers (like RC4 or ChaCha20)
    * In this program, using the XOR cipher on a string will output hex values, since some ASCII values that come out of the XOR operator are not printable
    * To decrypt, you just have to input those same hex values back (IN THE FORMAT OF 0x00), and input the key
    * More info about this will be in the section of the README titled "Hex Parsing"
    * This cipher is a reciprocal cipher, meaning encrypting and decrypting do the same thing
* Now for Base64:
    * It starts by taking three inputted bytes or characters at a time, and packing them together into one giant variable full of bits (1s and 0s)
        * Since each byte is 8 bits, this equates to 24 total bits
    * Then, it separates these bits into four unsigned 6-bit numbers (with values from 0-63)
    * Finally, it converts these values into base64 characters:
        * 0-25: A-Z (capital letters, A=0 Z=25)
        * 26-51: a-z (lowercase letters, a=26 z=51)
        * 52-61: 0-9 (digits, 0=52 9=61)
        * 62: + (or - in url-safe Base64)
        * 63: / (or _ in url-safe Base64)
    * It also appends the end with equal signs depending on how many letters (or bytes) the input was
    * If the # of inputted chars/bytes, when divided by 3, gives a remainder of
        * 0: Nothing is appended
        * 1: Two equal signs are appended "==" at the end
        * 2: One equal sign is appended "=" at the end
    * Base64 itself isn't really a cipher, rather a visual way to represent bytes and files that aren't text
    * Though it usually looks incredibly cryptic because its such a random string of letters, sometimes appended with an equal sign or two
* Now the RC4 Cipher:
    * RC4 is one of those ciphers that use XOR as a part of their steps
    * It first takes a keyword, just like how Vigenere and XOR Ciphers do
    * It then takes a list of 256 numbers (numbered from 0-255), and shuffles them like so:
        * Get an integer "a" which starts at 0, aswell as an integer "b" which starts as 0
        * Set b to itself, added with the deck value at index a, added with the current letter of the key value
        * Swap the deck values at indexes a and b with eachother
        * Increment a by 1, and go to the next letter of the key (loop around if necessary)
        * b is **NEVER** reset to keep things unpredictable
    * This is iterated 256 times (once for each value)
    * That part of the cipher is known as the "KSA": Key-Scheduling Algorithm
    * After that, it actually encrypts:
        * We get an integer "a" which starts at 9, aswell as an integer "b" that starts at 0 (same as the KSA)
        * We set b to itself, added with the current deck value at index a (and loop around 256)
        * Then, we swap the deck values at indexes a and b (to keep things extra unpredictable), and add them together (and loop around 256) to get a new integer: c
        * We then do the XOR operator on the current char/byte with c to get our encrypted value
        * Again here, b is **NEVER** reset to keep things even more unpredictable
    * It iterates that for the total number of letters or bytes inputted, and outputs an encrypted text or file
    * Since this uses the XOR operator, string encryption outputs hex values, and decryption requires hex values inputted aswell
    * More info on the section titled "Hex Parsing"
    * This is the most complex, and thorough cipher in this program
    * This cipher was also the standard cipher for certain forms of encryption from the 90s to early 2010s
    * This cipher, just like XOR, is a reciprocal cipher, meaning encrypting and decrypting do the exact same thing (assuming you use the same key)
* And finally the ROT47 Cipher:
    * Since ASCII text has 94 readable characters (33-126, this excludes space), ROT47 takes advantage of that
    * It adds each inputted character by 47 (the exact halfway between 94), and makes sure its a readable character (loops around if its over 126)
    * For files, it's not as compatible, so it has to do a check first if the inputted byte is between 33-126 inclusive, so the implementation for that in this program isn't too great
    * Spaces never get mutated/encrypted
    * This cipher is incredibly simple and easy to crack

## Hex Parsing
* Some cipher decryptions (XOR and RC4) require you to input hex values in a VERY specific manner
    * First two values MUST be 0x (the x is not case sensitive, you can input as 0x or 0X)
    * The next two values MUST be the hex value (they must be two digit values, and require a trailing 0 if needed)
    * Put together, this looks like "0x00" (hexval: 0)
    * For multiple hex values, you MUST separate them with a space
    * An example of a properly formatted hex input is as follows: "0x00 0x53 0xa6 0x3f"

## How to run this program?
1. Download the program for your OS at the release link: <https://github.com/sbhi-cs/string-file-encryptor/releases/tag/V1.1>
    * When downloading, save it in a folder or area you will remember!!
2. Open your computers terminal window, and navigate to the folder where you saved the program
    * This can most simply be done by finding the folder the program is saved in, right clicking on it, and selecting the "open in terminal" option (not sure if this is how it works on linux though)
    * You can also open bash or powershell and navigate there using the "cd" command
3. In the terminal window, run the program **WITH** the 3 CLI arguments
    * Windows: ./encryptor-windows.exe -e -s -c (change arguments to whatever you need it to be)
    * Linux: ./encryptor-linux -e -s -c (change arguments to whatever you need it to be)
# BOOM! You can now encrypt whatever you want with these 3 ciphers!!

## Slight Disclaimer:
* Just note though: Don't encrypt anything serious with this, all of the implemented ciphers are breakable
* Not to mention I wrote all these ciphers by hand, which is breaking the #1 rule of cryptography (I think)
* It's just a fun little CLI toy to play around with and mess with random ciphers
* Maybe even to just encrypt non-serious files and send them to your friends to mess with them :D
* Just don't put all your faith in these ciphers, they've been broken before, just a disclaimer

## Why did I make this?
* I sorta just knew about some ciphers and wanted to implement them in code
* Yea not anything crazy i sorta just knew a bit about cryptography and basic ciphers and found it interesting

## Images:

* Program encrypting "Hello there!" using the vigenere cipher with keyword "jim"
<img width="1602" height="209" alt="Screenshot 2026-12-20 023228" src="https://github.com/user-attachments/assets/8bb8d6d6-20ac-4809-8b8e-75b4ec3a234b" />


# Hope you find this cool :D
