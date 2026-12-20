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
* And finally the A1Z26 Cipher:
    * This cipher is probably the simplest (and worst) of them all
    * It converts each character to a value from 1-26, where a=1, z=26, and everything else is in between
    * Characters are separated with a hyphen (in this program)
    * For example: "abcde" would be encoded as "1-2-3-4-5"
    * This cipher doesn't really work that well and can be spotted very easily, I just added it for fun :D
    * Note for the program: This cipher doesn't work as a file encryptor (for obvious reasons)
    * Another note for the program: non alphabetic characters (including spaces) don't work here, its just a bunch of lowercase letters that will be outputted when decrypting

## How to run this program?
1. Download the program for your OS at the release link: <https://github.com/sbhi-cs/string-file-encryptor/releases/tag/V1.0>
    * When downloading, save it in a folder or area you will remember!!
2. Open your computers terminal window, and navigate to the folder where you saved the program
    * This can most simply be done by finding the folder the program is saved in, right clicking on it, and selecting the "open in terminal" option (not sure if this is how it works on linux though)
    * You can also open bash or powershell and navigate there using the "cd" command
3. In the terminal window, run the program **WITH** the 3 CLI arguments
    * Windows: ./encryptor-windows.exe -e -s -c (change arguments to whatever you need it to be)
    * Linux: ./encryptor-linux -e -s -c (change arguments to whatever you need it to be)
### BOOM! You can now encrypt whatever you want with these 3 ciphers!!

## Why did I make this?
* I sorta just knew about some ciphers and wanted to implement them in code
* Yea not anything crazy i sorta just knew a bit about cryptography and basic ciphers and found it interesting

## Images:

* Program encrypting "Hello there!" using the vigenere cipher with keyword "jim"
<img width="1602" height="209" alt="Screenshot 2026-12-20 023228" src="https://github.com/user-attachments/assets/8bb8d6d6-20ac-4809-8b8e-75b4ec3a234b" />


# Hope you find this cool :D
