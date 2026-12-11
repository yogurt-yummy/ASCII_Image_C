# ASCII_Image

Hey everyone , I made a Image to ASCII art converter. And I plan to learn to covert video to ASCII art soon, so this is like among my initial steps . I made something similar before too , but didnt publish it anywhere so this time i tried making the image to ASCII art but while also learning to use more thing like new library which reads the directory and also ncurses library becuase getch wont work on linux , lol.

## Features

- On program tutorial which teaches user how to use the program and navigate through it inside the program
- Arrow key naviagation , which makes using it much more easier
- Directory reading so that you just keep the image on the "Images" folder and see the option in the program
- Two conversion method
  - Per-Pixel Mapping -> More deatiled but requires zoom out as all of the pixels of the image is converted into characters and since the characters are toooo big if we compare it with pixels and thats why the image becomes too big and hence requires zoom out . Also since it converts each pixels into character it also looks abit more detailed.
  - Pixel Skipping -> In this method , some of the pixels are skipped from the image inorder to fit the terminal of the user . and this is also one of the reason why the detailing is abit compromised .

## Install guide

```bash
git clone https://github.com/yogurt-yummy/ASCII_Image_C.git
cd ASCII_Image_C
./installer.sh
./ASCII_Image
```

## AI DISCLOSURE
I used AI for especially 3 things.
1. I made Installer.sh using AI (Claude in web), though it has nothing to do with my time , and my code , it just installs the external library which is required by my program to function.
2. I used AI to learn the syntax of the libraries with which I was not familiar .
3. I used AI for for debugging especially the workflow , i mean as i kept adding new function i was having difficulity in understanding where the flow was going and at that time I used AI.

## Sample Image

<img width="1066" height="1450" alt="Screenshot From 2026-12-10 05-33-52" src="https://github.com/user-attachments/assets/5daffb76-883a-4d6b-a020-f03591b2471c" />


Thank You , I hope you enjoy using this program and I promise to make Video to ASCII art sooon!!!
