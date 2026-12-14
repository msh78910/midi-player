#include <stdio.h>
#include <string.h>
#include "MIDI_header.h"
#include <soundio/endian.h>
#include <soundio/soundio.h>

int beep(float freq, int len);

// Run: gcc main.c beep.o libsoundio.so.2 -lm
unsigned int menu();
int openFile(const char *address);
int openTXT(const char *address);
uint8_t *swapBytes(const int n, char *byte);
HeaderChunk* readHeader(FILE *fptr, uint32_t length, char *ch_type);
int openMIDI(const char *address);
int displayFileName(const char *address);
int isCorrupted_MIDIFile(FILE *file);
int playMIDI(FILE *file);

int main(int argc, char **argv)
{
    printf("%s\n", "Play MIDI Files!");
    int len = beep(500.0f, 1000);

    if (argc < 2)
    {
        unsigned int choice;
        while ((choice = menu()) != 0)
        {
            if (choice == 1 || choice == 2)
            {
                printf("%s", "Please Enter the address:\n");
                char address[100];
                // scanf("%99s", address); // .99s نباشه؟
                fgets(address, 99, stdin);
                return openFile(address);
            }
            else if (choice == 3)
            {
                /* Log */
            }
        }
    }
    else if (argc == 2)
        return openFile(argv[1]);
    else
        printf("%s\n", "Usage: `./a.out <midi file address>` or just run `./a.out` to see the menu");

    puts("Read the MIDI file successfully");
    return 0;
}

unsigned int menu()
{
    printf("%s\n%s\n%s\n%s\n", "Select one of these:",
           "1- Play a .txt File", "2- Play a binary File (.midi)", "0- Exit the app");
    unsigned int choice;
    scanf("%d", &choice);

    return choice;
}
int openFile(const char *address)
{
    unsigned int midilen = strlen(".midi"); // 5
    unsigned int midlen = strlen(".mid");   // 4
    unsigned int txtlen = strlen(".txt");   // 4

    unsigned int len = strlen(address);
    if (strcmp(&address[len - midilen], ".midi") == 0 || strcmp(&address[len - midlen], ".mid") == 0)
        return openMIDI(address);
    else if (strcmp(&address[len - txtlen], ".txt") == 0) // len-txtlen = len-4
        return openTXT(address);
}
int displayFileName(const char *address)
{
    char fileName[100];
    strcpy(fileName, address); // strsep
    char *token = strtok(fileName, "/");
    while (token != NULL)
        token = strtok(NULL, "/");
    printf("%s`%s` ...\n", "Playing ", fileName + strlen(fileName) + 1);
}
int openTXT(const char *address)
{
    FILE *fptr;
    if ((fptr = fopen(address, "rbx")) == NULL)
    {
        printf("%s\n", "couldn't open the txt file");
        return 1;
    }
    else
    {
        displayFileName(address);

        size_t nfreq = 99;
        miditxtfile midi[nfreq];
        miditxtfile *p = midi;

        /*
            -N G4 -d 500
            -n -N C4 -d 500
        */
        char sign[3];
        double value;
        fscanf(fptr, "%s %lf", sign, &value);

        while (!feof(fptr))
        {
            if (strcmp("-N", sign) == 0)
            {
                double k = C3;
                (*p).freq = value;
            }
            else if (strcmp("-d", sign) == 0)
            {
                (*p).len = value;
            }
            else if (strcmp("-n", sign) == 0)
            {
                p++;
            }
            fscanf(fptr, "%s %lf", sign, &value);
        }

        for (size_t i = 0; i < nfreq; i++)
        {
            beep(midi[i].freq, midi[i].len);
        }
        fclose(fptr);
        return 0;
    }
}

void WriteVarLen(register long value, FILE *outfile)
{
    register long buffer;
    // به کامپایلر پیشنهاد می‌کند که متغیر را در رجیستر cpu ذخیره کند.
    // اما اینکار منسوخ شده و کامپایلرهای مدرن خودشان بهینه سازی های لازم رو انجام میدن و این پیشنهادات رو نادیده می‌گیرن
    buffer = value & 0x7f;
    while ((value >>= 7) > 0)
    {
        buffer <<= 8;
        buffer |= 0x80;
        buffer += (value & 0x7f);
    }
    while (true)
    {
        putc(buffer, outfile);
        if (buffer & 0x80)
            buffer >>= 8;
        else
            break;
    }
}
int ReadVarLen(FILE *infile)
{
    register int value;
    register char c;
    if ((value = getc(infile)) & 0x80)
    {
        value &= 0x7f; // 0111 1111
        do
            value = (value << 7) + ((c = getc(infile)) & 0x7f);
        while (c & 0x80);
    }
    return value;
}

uint8_t *swapBytes(const int n, char *byte)
{
    for (int i = 0; i < (n + 1) / 2 ; i++)
    {
        char temp = byte[i];
        byte[i] = byte[n - 1 - i];
        byte[n - 1 - i] = temp;
    }
    return &byte[0];
}

HeaderChunk* readHeader(FILE *fptr, uint32_t length, char *ch_type)
{
    // آیا تغییر استراکت داخل تابع باعث میشه که const بودن آدرسش بیهوده بشه و ممنوعه؟
    HeaderChunk temp = {"", 0, 0, 0, 0}; // نحوه initialize کردن پوینتری نیاز به {} داره؟
    HeaderChunk *hch = &temp;
    // پوینتر آدرس میگیره. مساوی کردنش با محتوای { } ارور میده.
    // اما اگه initial نکنیمش، محتوا اعضاش، صفر نیست. چیزای عجیبی میشه.
    // پس اول خود struct رو میسازیم، تا محتواش صفر بشه، سپس آدرسش رو میدیم به پوینتری که لازمه داریم.
    memcpy(hch->type, ch_type, 4); // ch.type
    hch->length = length;

    uint8_t data[hch->length];
    fread(&data, hch->length, 1, fptr); // or hch.length, hch.length or 1, hch.length ??
    hch->format = (uint16_t)data[0] << 8 | (uint16_t)data[1];
    hch->ntracks = (uint16_t)data[2] << 8 | (uint16_t)data[3];
    hch->division = (uint16_t)data[4] << 8 | (uint16_t)data[5];

    print_midi_header(hch);

    // return *hch;
    // return &temp;
    return hch; // همینجوری ریترن کنیم یا پوینتر بسازیم و مموری الوکیت کنیم؟
}

int openMIDI(const char *address)
{
    FILE *fptr;
    if ((fptr = fopen(address, "rbx")) == NULL)
    {
        printf("%s\n", "couldn't open the file");
        return 1;
    }
    else
    {
        displayFileName(address);

        uint8_t nchunks = 1;
        for (uint8_t i = 0; i < nchunks; i++)
        {
            Chunk ch = {"", ""};
            fread(&ch, sizeof(ch), 1, fptr); // چرا بده که یهو یه استراکت بخونیم؟ یعنی الان که ch فقط کاراکتر داره هم بده؟
            // printf("len before: %d %d %d %d\n", ch.length[0], ch.length[1], ch.length[2], ch.length[3]);
            // چطور یه آرایه by reference بفرستم و بعد نتیجه رو یهو در یه متغیر ۴ بایتی بخونم؟
            uint32_t length = (uint32_t)ch.length[0] << 24 |
                              (uint32_t)ch.length[1] << 16 |
                              (uint32_t)ch.length[2] << 8 |
                              (uint32_t)ch.length[3];

            // اگه از strcmp استفاده کنم، به علت نداشتن \0 خطر undefined behaviour وجود داشت
            if (memcmp(ch.type, "MThd", 4) == 0) 
            {
                HeaderChunk* hch;
                hch = readHeader(fptr, length, ch.type);
                // strcpy(hch.type, ch.type);
                // hch.length = length;

                // uint8_t data[hch.length];
                // fread(&data, hch.length, 1, fptr); // or hch.length, hch.length or 1, hch.length ??
                // hch.format = (uint16_t)data[0] << 8 | (uint16_t)data[1];
                // hch.ntracks = (uint16_t)data[2] << 8 | (uint16_t)data[3];
                // hch.division = (uint16_t)data[4] << 8 | (uint16_t)data[5];
                printf("%-15s%-15s%-15s\n", "HeaderType", "Length", "Data");
                printf("%-15.4s%-15u%u %u %d\n", hch->type, hch->length, hch->format, hch->ntracks, hch->division);

                nchunks += hch->ntracks;
            }
            else if (memcmp(ch.type, "MTrk", 4) == 0)
            {
                HeaderChunk tch = {"", 0, 0, 0, 0};
                strcpy(tch.type, tch.type);
                tch.length = length;
                uint8_t data[tch.length];
                fread(&data, tch.length, 1, fptr);

                printf("hi ");
            }
        }

        // test the MIDI file integrity
        int integrityStatusCode = 0;
        if ((integrityStatusCode = isCorrupted_MIDIFile(fptr)))
        {
            printf("%s%d\n", "file is curropted with the status code ", integrityStatusCode);
            return 1;
        }
        if (playMIDI(fptr))
        {
            printf("%s\n", "Error while playing the file ");
            return 1;
        }

        fclose(fptr);
        return 0;
    }
}

// returns 0 if integrated and healthy and ERROR_CODE if it's not
int isCorrupted_MIDIFile(FILE *file)
{

    return 0; // is integrated/healthy
}

int playMIDI(FILE *file)
{

    return 0;
}