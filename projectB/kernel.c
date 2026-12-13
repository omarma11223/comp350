// Omar Mahmoud
// kernel hello
/* Omar Mahmoud */
// nick fulciniti and trinity swai
void printchar(char letter);
void printString(char* word);
void read_string(char* array);
void readsector(char* array , int sector);
void handleInterrupt21(int ax , int bx , int cx , int dx);
void readFile(char* filename, char* buff, int* secsread);
void deletefileO(char* filename);
//void printdir(char* array);
main()
{
    char line[80];
    char buffer[13312];
    int sectorsRead;
    makeInterrupt21();
    interrupt(0x21,5,0,0,0);
    while(1){}
}




void printchar(char letter){
interrupt(0x10, 0xe * 256+ letter , 0,0,0);    // print a char
}

void printString(char* word){
int i=0;
int ax;
while(word[i] != '\0')              // loop through each character in  word
   {

ax =  0xe * 256 + word[i];
interrupt(0x10, ax, 0, 0,0);            // print each character incrementally
i++;
    }
}




void read_string(char* array){
int value = 0;
int i=0;
while ((value = interrupt(0x16 ,0,0,0,0)) != 0xd)
  {
    if (value == 0x8){

        i = i-1;
        printchar(value);                       // figured it out the hardway. everytime we use interrupt 10 the cursor is moved one position to the right
        printchar(' ');                         // so  that when we write then next character it doesn't overwrite the first. which has caused  me to write the backspace twice. the first
        printchar(value);                       // to  move the cursor back but the second one  to counteract interrupt 10 so that when we  press back space again we can remove the next letter.
        }else {

array[i] = value;
printchar(value);
i++;
    }
  }
array[i] = 0xa;
array[i+1] =0x0;
printchar('\n');    // added new line and then carriage return which is basically starting at the beginning of line. so we mimick endl.
printchar('\r');

}



void readsector(char* array, int sector){
    int ah=2;
    int al=1;
    int bx = array;
    int ch =0;
    int cl = sector + 1;
    int dh =0;
    int dl = 0x80;
    int ax =ah*256+al;
    int cx =ch*256+cl;
    int dx =dh*256+dl;

    interrupt(0x13,ax , bx, cx , dx);   // read sector interrupt

}

void executeProgram(char* name){
char buffe[13312];
int i = 0;
int sectors;
readFile(name, buffe, &sectors);            // read file and put it in buffer
for (i = 0; i < sectors *512 ;i++){         // use putInMemory to  put  sectors in memory
    putInMemory(0x2000, i ,buffe[i]);
     }
    launchProgram(0x2000);
}


void readFile(char* filename, char* buff, int* secsread)
{
int i = 0;
char dir[512];
int entry = 0;
int j = 0;
int k = 0;
int place = 0;
int offset = 0;
int found = 0;
*secsread = 0;
readsector(dir,2);
while(filename[i] != '\0'){
    buff[i] = filename[i];
    i++;
    }
for (entry = 0; entry < 16; entry++){               // loop through every entry
    for(j = 0  ;  j < 6 ; j++){                         // loop through name bits
      if (filename[j] == dir[entry*32+j]){          // check if filename is identical the char in name bit and increase count if found an indentical char
        if (filename[j] == 0){
                found =1 ;
                break;
        }
      }
    }

      if(found == 1){
            place = entry;                  // save entry position  in variable place.
       for (k = 6; k < 32 ; k++){
            if(dir[place*32+k] == 0){              // if there are no sectors which is probably never going to happen we break out of the loop. just safety.
                    break;                              // so that when we have loop through all the sectors we break out of the loop. base condition ish.
            }
            readsector(buff + offset ,dir[place*32+k]);             // read sectors as we  loop through them.
            offset = offset + 512;
            (*secsread)++;

      }
        break;
    }
  }
     if(found == 0 ){
        printString("no file found\r\n ");
        }

}




void terminateProgram(){
    char shellname[6];
         shellname[0]='s';
         shellname[1]='h';
         shellname[2]='e';
         shellname[3]='l';
         shellname[4]='l';
         shellname[5]='\0';

        executeProgram(shellname);
}




void writesector(char* array, int sector){
    int ah=3;
    int al=1;
    int bx = array;
    int ch =0;
    int cl = sector + 1;
    int dh =0;
    int dl = 0x80;
    int ax =ah*256+al;
    int cx =ch*256+cl;
    int dx =dh*256+dl;

    interrupt(0x13,ax , bx, cx , dx);

}

/* void printdir(char* array){              still attempted to write print dir in kernel but  then gave up and wrote it in shell like i was supposed to
char directory[512];
char name[30];
char sectors[30];
int section = 0;
int i = 0;
int j = 0;
int reset = 0;
int counter = 0;
int inc= 0;
readsector(directory, 2);
    for(section = 0; section <16 ; section++){
                for(reset = 0; reset < 30; reset++){
                    name[reset] = 0;
                    sectors[reset] = 0;
                }
           if(directory[section*32+0] == '\0'){
                continue;
            }
        for(i = 0;  i < 6 ; i++){
            if(directory[section*32+i] != '\0'){
                   name[i] = directory[section*32+i];
            }else{
                break;
            }
        }
        for(j = 6; j < 31 ; j++){
            if(directory[section*32+j] != '\0'){
                counter = counter +1;
                sectors[inc] = directory[section*32+j];
                inc = inc + 1;
            }else{
                   break;
            }
        }
            inc = 0;
            for (i = 0; i < 1 ; i++){
                printString(name);

                for(j = 0; sectors[j] != 0; j++){
                        printchar(sectors[j] +'0');
                        printchar(' ');

                 }

                 printString("\r\n");


            }
     }
}
*/
void deletefile( char* filename){
    char dir[512];
    char map[512];
    char sectors[30];
    int sectorbyte= 0;
    int namebyte = 0;
    int found= 0 ;
    int section = 0;
    int read = 0;
    int i = 0 ;
    int j = 0;
                                 // trying to fill sectors with zero's not getting expected output out of this function. so eliminating small things first.
    int count = 0;
    readsector(dir, 2);
    readsector(map, 1);
        for(  j = 0; j < 30 ; j++){
            sectors[j] = 0;
        }
        for(section = 0; section < 16 ; section++){
                count = 0;
                for(namebyte = 0  ; namebyte < 6 ; namebyte++){
                    if(dir[section*32+namebyte] == filename[namebyte]){
                            count = count +1;
                    }
                    if(count >=5 && dir[section*32+0] == filename[0] && dir[section*32+5] == filename[5]){
                        dir[section*32+0] = 0;
                        found = 1;
                    }
               }
                if (found == 1){
                for (sectorbyte = 6 ; sectorbyte < 32 ;  sectorbyte++){
                       if(dir[section*32+sectorbyte] !=  0){
                        sectors[read] = dir[section*32+sectorbyte];
                        read= read + 1;
                    } else{

                        break;
                      }
                }
               }
          }
            for (i = 0 ; i < 30 && sectors[i] != 0 ; i++){
                map[sectors[i]] = 0;
            }

writesector(dir , 2);
writesector(map, 1);
}

void writefile(char* buffer, char* filename, int sectornum){
        char  map[512];
        char  dir[512];
        char  sectors[30];
        int   section = 0;
        int   namebyte = 0;
        int   sectorbyte = 0;
        int   lookup = 0;
        int   apply= 0 ;
        int   inc = 0;
        int   write = 0;
        int   count = 0;
        int   inc2= 0;
        int   bu= 0;
        int   j= 0;
        readsector(dir ,2);
        readsector(map,1);
            for(j = 0; j < 30 ; j++){
                    sectors[j] = 0;
             }
        for(section = 0 ; section <16 ; section++){
            if(dir[section*32+0] == 0){
                for(namebyte = 0 ; namebyte < 6; namebyte++){
                        if(filename[namebyte] > 0 ){
                          dir[section*32+namebyte] = filename[namebyte];
                       }else{
                              dir[section*32+namebyte] =  0;
                        }
                 }
                break;
            }
        }

                for(lookup = 4; lookup < 512; lookup++){
                        if(map[lookup] == 0 && apply != sectornum){
                                map[lookup] = 0xFF;
                                apply = apply+1;
                                sectors[inc] = lookup;
                                inc = inc+1;
                         }
                 }

             for( ; section < 16 ; section++){
                        count = 0;
                for(namebyte = 0 ; namebyte < 6; namebyte++){
                        if(dir[section*32+namebyte] == filename[namebyte] ){
                            count = count +1 ;
                       }

                 }

                if(count >=5 && dir[section*32+0] == filename[0] &&dir[section*32+5] == filename[5]){
                           for (sectorbyte = 6 ; inc2 < inc ; sectorbyte++){
                                    dir[section*32+sectorbyte] = sectors[inc2];
                                        inc2 = inc2+1;
                             }
                        for( ; sectorbyte < 32; sectorbyte++){
                                dir[section*32+sectorbyte] = 0;
                        }
                  }
           }
            for( inc2 = 0; inc2 < inc; inc2++){
                   writesector(buffer+bu, sectors[inc2]);
                    bu= bu+512;
               }
writesector(dir,2);
writesector(map,1);

}


void handleInterrupt21(int ax, int bx, int cx, int dx){
    if(ax == 0){
       printString(bx);
    }else if (ax == 1){
            read_string(bx);
    }else if(ax == 2){
            readsector(bx, cx);
    }else if (ax == 3){
            readFile(bx, cx , dx);
    }else if (ax == 4){
            executeProgram(bx);
    }else if(ax == 5){
        terminateProgram();
    }else if(ax == 6){
        writesector(bx, cx);
    }else if(ax == 7){
        deletefile(bx);
    }else if(ax == 8){
        writefile(bx, cx, dx);
    }else{
        printString("Error , wrong input choose a number between 0 and 9 ");
  }
}


