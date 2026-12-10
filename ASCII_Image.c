#define STB_IMAGE_IMPLEMENTATION // As I learnt , #define STB_IMAGE_IMPLEMENTATION is used to also include the implementation of the header file which is stb_image in our case. And Also it is written before including the header file beacuase it tells the header file to include its implementation . If we include it after #include "stb_image.h" we wont be able to activate the implementation section
#include "stb_image.h"           // Including the header file we downloaded
#include <stdio.h>               // Including the standard input output library so that we could use functions like printf , scanf and more
#include <ncurses.h>             // I am including this library(external) to use getch() especially . (just wanted to make someting like navigation through a sort of story) btw it takes over the terminal to use its own function , dont know why but it sound scary
#include <dirent.h>              // I am including this library as read the current directory and also scan the images file in the directory (it might make the user experience better and i also might learn something new.)
#include <string.h>              // I am including this library because I have to work with strings especially in displaying the images name.

int calculate_brightness(int, int, int);                                  // This is function decleration and I am writing this to declare that this to tell me program that this funciton exists.
int calculate_symbol_index(int);                                          // This is another function decleration
int greet_01(void);                                                       // I am declaring this funciton for instruction / greeting
int greet_02(void);                                                       // I am declaring this function for instruction / greeting
int greet_03(void);                                                       // I am declaring this function for instructions
int check_image_validity(unsigned char *);                                // I am declaring this function for check if the image exist or not , or if its valid type or not
void per_pixel_mapping(int, int, int, unsigned char *, const char arr[]); // I am declaring this function for converting image to ascii using certain method of conversion called per_pixel_mapping
// int choose_image(void);                                                   // I am declaring this function to make a choose image sort of screen
int show_images(char[]);                                               // I am declearing this function to display all the names as the greet_03 function has become abit too big ig
void pixel_skipping(int, int, int, unsigned char *, const char arr[]); // I am declearing this function for converting image to ascii art by skipping some pixels so that it already fits in the terminal without needing to zoom out
int choose_method(void);                                               // I am declearing this function for letting user choose which mehtod they want to use while converting image to ASCII art

// The below is function definition . Here I write the actual code of the function , like what it does and stuff
int calculate_brightness(int red_value, int green_value, int blue_value)
{
    int brightness = ((30 * red_value) + (59 * green_value) + (11 * blue_value)) / 100; // This is the formula I leanrt to calculate the brightness
    return brightness;
}

// I am making this function to calculate the index value with the help of which , we will be deciding which symbol to use at any particular brightness
int calculate_symbol_index(int brightness)
{
    int symbol_index_value = (brightness * 10) / 256; // This formula ensures that the brightness value stayes int he range of 0 to 9 , as we have use only 10 chars ranging from index 0 to 9
    return symbol_index_value;
}

// I am making this function to instruct use on how to use my program (this one function especially is only for prinitng hello though)
int greet_01(void)
{

    initscr(); // initscr function modifies the terminal making it ready for getch (and maybe other fucntions which the ncurses library might provide) through external library

    clear();

    printw("\nHello!\n\n\n\n"); // This is abit annoying but the ncurses library uses printw function instead of printf , I tried using initilizing and endinf the its use only in getch , but the terminal output was getting abit weird and was recommended to use it this way.
    printw("\n");
    printw("Press ESC to exit the program.\n");
    printw("Press ENTER to continue...");

    refresh();

    int user_key = getch();

    clear(); // clearing the screen

    refresh(); // refreshing the terminal

    endwin(); // endwin is a function from ncurses which just resets the terminal to its normal state

    // printf("You Pressed %d .\n", user_key);

    return user_key;
}

// Another function to continue the instruction
int greet_02(void)
{

    initscr();

    clear();

    printw("\nI will tell you how to use this Image to ASCII ART converter. Ready ?\n\n\n\n");

    printw("\n");
    printw("Press BACKSPACE to go back...\n");
    printw("Press ENTER to continue...");

    refresh();

    int user_key = getch();

    endwin();

    return user_key;
}

// A function to show and choose the image

int show_images(char selected_image_name[])
{
    initscr();
    keypad(stdscr, TRUE); // I leanrt that this is required in order to enable the readings of arrow keys which we will be using later on
    int selected_image = 0;
    int user_key = -1; // I am writing just a random number here , As soon as the user press any key , it will be changed , so not a big issue keeping it 0001 ig

    int user_choosen_image_number;

    char image_names[500][100];
    int image_counter = 0;

    clear();

    printw("\nChoose any image from the directory : \n");

    printw("Choose any images :\n");

    // First we open the directory
    DIR *directory = opendir("./Images");

    // Then we check if the directory is successfully opened or not
    if (directory == NULL)
    {
        printw("Error opening directory.\n");
        endwin();
        return 1;
    }
    else
    {
        printw("Opened Directory Successfully.\n");
    }

    // dirent is a pre-made structure provided by the dirent library
    struct dirent *entries;
    int i = 0;

    // Now we put the values in entries from the directory
    while ((entries = readdir(directory)) != NULL)
    {                                                      // It checks the directory untill it reaches end (readdir returns NULL when it reaches the end)
        char *extension = strrchr((entries->d_name), '.'); // strrchr here search the last . and stores it in extension variable
        if ((extension != NULL) && ((strcmp(extension, ".jpg") == 0) || (strcmp(extension, ".jpeg") == 0) || (strcmp(extension, ".png") == 0) || (strcmp(extension, ".tga") == 0) || (strcmp(extension, ".bmp") == 0) || (strcmp(extension, ".psd") == 0) || (strcmp(extension, ".gif") == 0) || (strcmp(extension, ".hdr") == 0) || (strcmp(extension, ".pic") == 0) || (strcmp(extension, ".ppm") == 0) || (strcmp(extension, ".pgm") == 0)))
        {
            strcpy(image_names[i], entries->d_name); // If the file has image extension, we store it in another variable
            image_counter++;                         // I am just counting the image , it will come handy later while printing them
            i++;
        }
    }
    printw("Number of images found = %d .\n", image_counter);

    while (user_key != 27)
    {
        clear();

        printw("\n");
        printw("||========================================================================================||\n");
        printw("||                                   Choose one Image                                     ||\n");
        printw("||========================================================================================||\n");

        printw("\n");

        for (int i = 0; i < image_counter; i++)
        {
            if (selected_image == i)
            {
                printw(" >%d. %s\n", i + 1, image_names[i]);
            }
            else
            {
                printw("%d. %s\n", i + 1, image_names[i]);
            }
        }
        refresh();
        user_key = getch();
        if (user_key == KEY_DOWN)
        {
            selected_image++;
            if (selected_image >= image_counter)
            {
                selected_image = 0;
            }
        }
        else if (user_key == KEY_UP)
        {
            selected_image--;
            if (selected_image < 0)
            {
                selected_image = (image_counter - 1);
            }
        }
        if ((user_key == KEY_ENTER) || (user_key == 10) || (user_key == '\n')) // KEY_ENTER didnt worked for me as I learnt thats why I am using the ASCII value instead
        {
            strcpy(selected_image_name, image_names[selected_image]);
            break;
        }
    }
    strcpy(selected_image_name, image_names[selected_image]);
    closedir(directory); // just closing the directory we opened earlier
    endwin();
    return selected_image;
}

// Another function to continue the instruction
int greet_03(void)
{

    char image_names[500][100]; // I guess accepting 500 images should be enough and i dont think images name will be any higher then 200 characters (hopefully)
    int image_counter = 0;

    initscr();

    clear();

    printw("\nOk, so first you will have to choose which image you want to convert to ASCII ART . \n");
    printw("There will be few samples , but you can always put more images inside the Images folder and compile this porgram to convert that image to ASCII Art. In the next page you will be asked to choose one image. ");

    printw("\n\n\n\n\n");

    printw("Press ENTER to continue .\n");
    printw("Press BACKSPACE to go back .\n");
    printw("Press ESC to force exit. \n");

    refresh();

    int user_key = getch();

    endwin();

    return user_key;
}

// I am making this function to let user choose which method they want to use , actually for code readers i will tell you here in short. I am going to use to method per-pixel-mapping and pixel skipping
int choose_method()
{
    initscr();
    keypad(stdscr, true);

    char methods[2][30] = {"Pixel Skipping (Recommended)","Per-Pixel Mapping"};
    int user_choice = 0;
    int user_key = -100; // random value, it will be replace anyway

    printw("\n");

    while (user_key != 27)
    {
        clear();
        printw("\nChoose one of the following method for conversion : \n");
        printw("\n");
        for (int i = 0; i < 2; i++)
        {

            if (i == user_choice)
            {
                printw("  >%d. %s\n", i + 1, methods[i]);
            }
            else
            {
                printw(" %d. %s\n", i + 1, methods[i]);
            }
        }
        if (user_choice == 1)
        {
            printw("\n\n");
            printw("||=====================================================================================||\n");
            printw("||                                                                                     ||\n");
            printw("|| NOTE : Per-Pixel Mapping is comparatively detailed but requires you to zoom out     ||\n");
            printw("|| after conversion and the reason is that it reads each and every pixels one by one   ||\n");
            printw("|| and all the pixels are assigned an ASCII character but in reality the ASCII         ||\n");
            printw("|| characters are wayyyy bigger then a single tiny pixel, thats why the dimenstions of ||\n");
            printw("|| the ASCII are bigger then the actuall image size and thats why it might require     ||\n");
            printw("|| zooming out. I wonder anyone would read this nerdy note ,lol.                       ||\n");
            printw("||                                                                                     ||\n");
            printw("|| How to Zoom out on terminal ? (just in case you dont know)                          ||\n");
            printw("|| => Press Ctrl (in keyboard) + Scrol down (in mouse)                                 ||\n");
            printw("|| OR                                                                                  ||\n");
            printw("|| => Press Ctrl + (Minus sign (-) or Plus sign (+)                                    ||\n");
            printw("|| Incase - or + sign doent work you can try holding shift key as well                 ||\n");
            printw("|| that should hopefully fix it =)                                                     ||\n");
            printw("||=====================================================================================||\n");
            printw("\n\n");
        }

        if (user_choice == 0)
        {
            printw("\n");
            printw("||=====================================================================================||\n");
            printw("||                                                                                     ||\n");
            printw("|| NOTE : Some of the pixels in Pixel Skipping mehtod are skipped to fit the terminal  ||\n");
            printw("|| and thats why the detailing might not be as good as Per-Pixel Mapping method,       ||\n");
            printw("|| thought that method has it own pian , lol >.<                                       ||\n");
            printw("||                                                                                     ||\n");
            printw("||=====================================================================================||\n");
        }
        refresh();
        user_key = getch();

        if (user_key == KEY_DOWN)
        {
            if (user_choice == 1)
            {
                user_choice = 0;
            }
            else
            {
                user_choice++;
            }
        }
        if (user_key == KEY_UP)
        {
            if (user_choice == 0)
            {
                user_choice = 1;
            }
            else
            {
                user_choice--;
            }
        }
        refresh();

        if ((user_key == 10) || (user_key == KEY_ENTER) || (user_key == '\n'))
        {
            endwin();
            return user_choice;
        }
    }
    endwin();
    return -1; // just return the method user selected
}
// I am making this function to check the validity of the image choosen by the user
int check_image_validity(unsigned char *image)
{
    if (image == NULL)
    {
        printf("Error loading image . Reason : %s.\n", stbi_failure_reason());
        return 1;
    }
    else
    {
        printf("Image loaded successfully.\n");
        return 0;
    }
}

// I am making the function to convert the image to ascii art pixel by pixel , i learnt that this method is called per-pixel mapping

void per_pixel_mapping(int original_height, int original_width, int required_channel, unsigned char *image, const char ascii_symbols[])
{

    // Now we select the pixel position form the image
    int pixel_index;
    int original_row;
    int original_column;

    for (original_row = 0; original_row < original_height; original_row++) // Let me explain why we used < and not <= , this one was abit confusing to me but i got it now , so the width and heiht returned by the stbi_load function is the number of pixels , so they start from one , but while reading those pixels , we get array where indexing starts from 0 , thats why we use < and not <= . This applies to the loop below as well , i.e. original_column < original_width .
    {
        for (original_column = 0; original_column < original_width; original_column++)
        {
            pixel_index = ((original_row * original_width) + original_column) * required_channel; // Here lemme explain the formula myself , so , here , row * width takes us to the current row and adding column will take us to the current position , and we multiple with required channel , which is 3 here represent the red , green and blue value of the particular pixl . so we are reading those 3 value of each pixel.

            // printf("%d\t",pixel_index); If you try to print pixel index like i did , you will see that the difference in each index is 3 . and this is beacuase we take the pixel and skip 3 values of it as it would give rgb value of the same pixel

            unsigned char red_value = image[pixel_index]; // we use unsigned char here because the rgb value of the pixel is exactly ranging from 0 to 255 , and the unsigned char stores exactly upto 255 . So , its like made for this.
            unsigned char green_value = image[pixel_index + 1];
            unsigned char blue_value = image[pixel_index + 2];

            int brightness_returned = calculate_brightness(red_value, green_value, blue_value); // This is function call. I am using the function I decleared earlier
            // printf("Brightness : %d \n",brightness_returned); I printed it only for checking

            int symbol_index_value = calculate_symbol_index(brightness_returned);

            // printf("Symbol_index_value = %d\n",symbol_index_value);

            printf("%c", ascii_symbols[symbol_index_value]);
        }
        printf("\n");
    }
    printf("\n\n");
    // I am adding this small instruction here as well incase the user didnt see or read the NOTE.
    printf("||=============================================================||\n");
    printf("||           You may need to ZOOM OUT to see the full ART      ||\n");
    printf("||=============================================================||\n");
    printf("\n");
}

// The below function is also almost same like the upper per_pixel_mapping version but with abit poor quality as we skip some the the pixel so that the output could fit inside the terminal without needing to zoomout.
void pixel_skipping(int original_height, int original_width, int required_channel, unsigned char *image, const char ascii_symbols[])
{

    int pixel_index;
    int original_row;
    int original_column;

    int terminal_height; // Now I will also learn and implement the ascii drawing by reading the terminal width and height
    int terminal_width;  // Same goes for the width

    int user_key; // I will be using it because i need to user to press enter to close the program and if i dont use it the program would close instantly (wont even get the glimpse of the art , lol)

    initscr();

    // now we read one of the function provided by the ncurses to calculate the widht and height of the terminal
    getmaxyx(stdscr, terminal_height, terminal_width); // lemme explain this so that i could remeber it as well , as i myself am using this thing for the first time
    // so here actualy getmaxyx is combined form of get + max + y (height) + x (width) . I thought something like getmaxxy would also exist where we put width first in syntax but it doesnt , wise there was one . anyway , it was less scary then i expected it would be , lol
    // printw("Termainal height : %d .\n",terminal_height);
    // printw("Terminal Width : %d .\n",terminal_width);

    int width_to_skip = (original_width + terminal_width - 1) / terminal_width;     // This is the formula we use to determine how many pixels to skip in the width
    int height_to_skip = (original_height + terminal_height - 1) / terminal_height; // This is the formula we use to determine how many pixels to skip , this time this one is for height obviously

    clear();

    for (original_row = 0; original_row < original_height; original_row = original_row + height_to_skip)
    { // first i will try by skipping 4 pixels (vertically here), if it looks good then i will just let it be
        for (original_column = 0; original_column < original_width; original_column = original_column + (width_to_skip * 1.7))
        { // then i also try skiping 4 pixels (horizontally here), and again if it looks good i will just leave it
            pixel_index = ((original_row * original_width) + original_column) * required_channel;

            unsigned char red_value = image[pixel_index];
            unsigned char green_value = image[pixel_index + 1];
            unsigned char blue_value = image[pixel_index + 2];

            int brightness_returned = calculate_brightness(red_value, green_value, blue_value);

            int symbol_index_value = calculate_symbol_index(brightness_returned);

            printw("%c", ascii_symbols[symbol_index_value]);
        }
        printw("\n");
    }
    refresh();

    printw("Press Enter to close the program.\n");

    while (1)
    {
        user_key = getch();
        if (user_key == 10)
        {
            break;
        }
    }

    endwin();
}

int main()
{
    char image_name[100]; // A varibale for storing the name of the image
    int original_width;
    int original_height;
    int original_channel;
    int required_channel = 3;
    int user_key_returned;
    int current_function = 1;
    int selected_image_index = -1; // Here i am using the invalid index so that incase if this value goes to the the conversion function , the wrong image doesnt gets made
    int selected_method = -1;
    char image_path[150];

    const char ascii_symbols[] = " .:-=+*#%&"; // These are the symbols in sequence , which we will be ploting , by using the brightness value

    int while_loop_running = 1; // I had to make this function in order to exit the while loop below when its job is done .

    while (while_loop_running == 1)
    {
        switch (current_function)
        {
        case 1:
        {
            user_key_returned = greet_01();

            if (user_key_returned == 10)
            {
                current_function++; // Going to to the next function
            }
            else if (user_key_returned == 127)
            {
                return 1; // Going back to the previous function
            }
            else if (user_key_returned == 27)
            {
                return 1; // For the force exit
            }
            break;
        }
        case 2:
        {
            user_key_returned = greet_02();

            if (user_key_returned == 10)
            {
                current_function++;
            }
            else if (user_key_returned == 127)
            {
                current_function--;
            }
            else if (user_key_returned == 27)
            {
                return 1;
            }
            break;
        }
        case 3:
        {
            user_key_returned = greet_03();

            if (user_key_returned == 1)
            {
                return 1;
            }

            if (user_key_returned == 10)
            {
                selected_image_index = show_images(image_name);
                snprintf(image_path, sizeof(image_path), "./Images/%s", image_name);
                current_function++;
                break;
            }
            else if (user_key_returned == 127)
            {
                current_function--;
            }
            else if (user_key_returned == 27)
            {
                return 1;
            }
            break;
        }
        case 4:
        {
            user_key_returned = choose_method();

            if (user_key_returned == -1)
            {
                current_function--;
            }
            else
            {
                selected_method = user_key_returned;
                while_loop_running = 0;
            }
            break;
        }
        }
    }

    unsigned char *image = stbi_load(image_path, &original_width, &original_height, &original_channel, required_channel); // stbi_load is a function provided by stb_image header file . Also i m trying to match the syntax with similar sort of varible name so that i could memoize it

    // Now we check if the image is actually loaded or not
    // If the image is not loaded for some reason , then stbi_load function will return NULL
    // I have made a function called check_image_validity function for this job, so i will just check and check its return value

    int image_validation_return_value = check_image_validity(image); // calling the function

    // I am writing the following check of the return value just to close the program instantly ,incase if the image provided by the user is invalid in someway.
    if (image_validation_return_value == 1)
    {
        return 1;
    }
    else
    {
    }
    // Now we use certain method as per the user choice
    if (selected_method == 1)
    {
        per_pixel_mapping(original_height, original_width, required_channel, image, ascii_symbols);
    }
    else if (selected_method == 0)
    {

        pixel_skipping(original_height, original_width, required_channel, image, ascii_symbols);
    }
    // printf("\nProgram as reached its end.\n");
    return 0;
}