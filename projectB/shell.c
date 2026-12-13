// Omar Mahmoud 
// Nick Fulciniti, Trinity Swai
int same(char* command, char*line, int n);
void addnametofree(char* dir, char* filename);
void getsectors (char* dir, char* filename, char* positions, int* count);
void findemptymap(char* map, char* touse, int n);
void zeroarray(char* array, int n);
void addsectorstofile(char* dir, char* filename, char* touse, int n );

main(){

char buffer[13312];
char line[80];
char strip[80];
int sectorsRead = 0;
int j = 0;
char* exec = "exec";
char* type = "type";
char* del = "del";
char* directory = "dir";
char* copy = "copy";
int entry = 0;
char* filename = strip+4;
char* filename2 = strip + 10;
int i =  0;
char dir[512];
char name[7];
int k =0;
int numsec= 0;
char touse[30];
char map[512];
char trans[512];
char positions[15];
char* create = "create";
int byte = 0;
int pred = 0;
int ede = 0;
int math = 0;
    while(1){
    syscall(0,"SHELL>");
    syscall(1, line);
    for ( i = 0; line[i] != '\0'; i++){
        if(line[i] != ' ' && line[i] != '\r' && line[i] != '\n'){
            strip[j] = line[i];
            j++;
        }
    }
    strip[j] = '\0';
    j = 0;


       if(same(create, strip, 5) == 1){
            zeroarray(buffer, 13312);
            byte = 0;
            syscall(1,line);
         while (line[0] != 0xa){
           for ( i = 0 ; line[i] != '\0' && byte < 10000; i++){
                buffer[byte] = line[i];
                byte++;
           }
                syscall(1,line);
        }
        syscall(0,buffer);
        pred = byte /512;
        ede = byte %512;
        if(pred >= 0){
            math = pred;
            if ( ede > 0){
                math = math+1;
               }
            }

            syscall(8, buffer, strip+6 , math);

            syscall(0, "\r\n");





   }else if(same(copy, strip,4) == 1){
        syscall(2,map,1);
        syscall(2,dir,2);
        addnametofree(dir, filename2);
        zeroarray(positions,15);
        getsectors(dir, filename, positions, &numsec);
        findemptymap(map, touse,numsec);

        for(i = 0; positions[i] != 0 ; i++){
                syscall(2, trans, positions[i]);
                syscall(6, trans, touse[i]);
            }
          addsectorstofile(dir, filename2, touse, numsec);
          syscall(6,map, 1);
          syscall(6,dir, 2);



    }else if(same(directory,strip,3) == 1){
        syscall(2,dir,2);
        for ( entry =0 ; entry < 16; entry++){
                if(dir[entry*32+0] == '\0'){
                         continue;
                 }
            for(k = 0 ; k <  6; k++){
                name[k]= dir[entry*32+k];
            }
                name[k] ='\0';
            syscall(0,name);
            syscall(0, "\r\n");
        }


    }else if(same(exec,strip,4) == 1 ){
        sectorsRead = 0;
        syscall(3, filename, buffer, &sectorsRead);
        if(sectorsRead == 0){
            syscall(0,"file not found\r\n");
         }else {
              syscall(4,filename);
        }
    }else if(same(type,strip, 4) == 1){
        syscall(3,filename, buffer, &sectorsRead);
                if(sectorsRead == 0) {
            syscall(0, "file not found\r\n");
           }else if(sectorsRead > 0) {
        syscall(0, buffer);
        syscall(0, "\r\n");
        }


       }else if(same(del,strip,3) == 1){
            sectorsRead = 0;
            syscall(3,strip+3, buffer, &sectorsRead);
            if(sectorsRead == 0){
                 syscall(0, "file not found\r\n");
                }else {
            syscall(7,strip+3);
          }

    }else{
        syscall(0,"BAD COMMAND\r\n");
        }
                syscall(5);

    }

}

int  same(char* command,char* line, int n){         // check if command and  input from user are the same.

      int i ;
      for (i= 0 ; i < n; i++){
            if(command[i] != line[i]){
                return 0;
            }
        }

        return 1;
}



void addnametofree(char* dir, char* filename){              // add name to a free  entry in dir just made it into a function
    int entry = 0;
    char*  ent = dir + entry*32;
    int j = 0;


            for(entry = 0; entry < 16 ; entry++){
                    ent = dir +entry *32;
                  if(ent[0] == '\0'){
                          for(j = 0 ; j < 6; j++){
                            ent[j] = filename[j];
                            }
                    break;
                    }

                }
}


void getsectors(char* dir, char* filename, char* positions, int* count){

int entry = 0;
char* ent = dir + entry*32;
int i = 0;
int index = 0;
int found = 0;
int j;

            for(entry= 0 ;entry < 16 ; entry++){
                    ent = dir +entry *32;                       // go through entries like with any dir
                    for(j = 0 ; j < 6 ; j++ ){
                            ent[j] == filename[j];
                            found = found + 1;
                    }
                    if (found = 6){                                   // looped through to find the exact name variable found marks the file being found
                        for(i = 6 ; i < 32 && ent[i] != 0; i++){
                                positions[index] = ent[i];
                                index++;
                                *count = *count = 1;
                            }

                        }
                        found = 0;           // reset found in case so we don't get a mash up between 2 files.

                }
}



void findemptymap(char* map, char* touse, int n){

int i = 0 ;
int index = 0;
int limit = 0;

            for(i = 4 ; i < 512; i++){
                if(map[i] == 0xFF){
                    continue;
                }else if (map[i] == 0x00 && limit < n){
                        map[i] = 0xFF;
                        touse[index] = i;
                        index++;
                        limit++;

                 }
               }
}



void zeroarray(char* array, int n){

int i = 0 ;
                for(i = 0 ; i < n ; i++){
                    array[i] = 0;

                    }
}


void addsectorstofile(char* dir, char* filename, char* touse , int n){

int entry = 0;
char* ent= dir+entry*32;
int i = 0;
int index = 0;

                for(entry = 0; entry < 16;  entry++){
                                ent = dir +entry *32;
                    if(ent[0] == filename[0] && ent[5] == filename[5]){
                        for(i = 6; index < n ; i++){
                                ent[i] = touse[index];
                                index++;

                        }
                      }
                  }
}


