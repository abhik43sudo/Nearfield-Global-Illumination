/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



#ifndef UTILITY_H
#define UTILITY_H

#include "dirent.h"

struct FILED
{
    char  dirname[256];
    char  filename[256];
    char  path[256];
    int   linescount;
    int   dir;
    int   file;
};


int totalcodelines = 0;
int filecount = 0;

int isEmpty(const char *str)
{
    char ch;
    do
    {
        ch = *(str++);

        if(ch != ' ' &&  ch != '\n' && ch != '\t' && ch != '\r' && ch != '\0')
            return 0;

    } while(ch != '\0');

    return 1;
}



void listFiles(char *basepath, struct FILED *filed)
{
    char path[1224];
    struct dirent *dp;
    
    DIR *dir = opendir(basepath);

    
    // base case
    if(!dir)
        return;
    
    while ((dp = readdir(dir)) != NULL)
    {
        if ((strcmp(dp->d_name,".") != 0) && (strcmp(dp->d_name,"..")!= 0))
        {
            // skip following
            if (    strcmp(dp->d_name, "BIN")       != 0 
                &&  strcmp(dp->d_name, "INCLUDE")   != 0
                &&  strcmp(dp->d_name, "OTHER")     != 0
                )
            {
                // skip following
                if (strcmp(dp->d_name, "audio")    == 0
                || strcmp(dp->d_name, "fonts")     == 0
                || strcmp(dp->d_name, "images")    == 0
                || strcmp(dp->d_name, "objects")   == 0
                )
                continue;

                // deal with following

                if(dp->d_type == DT_DIR)
                {
                    filed[filecount].dir = 1;
                    strcpy(filed[filecount].dirname, dp->d_name);
                }

                strcpy(path,basepath);
                strcat(path,"/");
                strcat(path,dp->d_name);

                if(dp->d_type==DT_REG)
                {
                    // deal with following types only
                    if ((strcmp(strrchr(dp->d_name, '.'), ".h")   == 0) 
                        ||  (strcmp(strrchr(dp->d_name, '.'), ".cpp") == 0)
                        ||  (strcmp(strrchr(dp->d_name, '.'), ".vs")  == 0)
                        ||  (strcmp(strrchr(dp->d_name, '.'), ".gs")  == 0)
                        ||  (strcmp(strrchr(dp->d_name, '.'), ".fs")  == 0)
                        ||  (strcmp(strrchr(dp->d_name, '.'), ".cs")  == 0))
                    {
                        
                        // skip following

                        if(strcmp(dp->d_name, "vmath.h") == 0)
                        continue;

                        filed[filecount].file = 1;
                        strcpy(filed[filecount].filename, dp->d_name);
                        strcpy(filed[filecount].path, path);

                        filecount++;
                    }
                } 

                listFiles(path, filed);
            }
        }
    }

    closedir(dir);
}

void countthecodelines(struct FILED *filed)
{
        FILE *fp = fopen(filed->path, "r");
        if (!fp)
        {
            fprintf(gpFile, "Could Not Open The File - %s\n", filed->filename);
        }

        char cLine[256];
        int linecount = 0;
        int count     = 0;

        while(!feof(fp))
        {
            linecount++;

            fgets(cLine, 256, fp);

            if (!isEmpty(cLine))
                count++;
            //else
                //printf("Empty Line No - %d\n", linecount);
        }

        // debug
        //fprintf(gpFile, "Lines of Code - %d\n", count);

        filed->linescount = count;
        
        totalcodelines += count;

        count = 0;
        linecount = 0;

        fclose(fp);
}

void CalculateTotalCodeLinesCount(void)
{
    // code

    char *path      = ".";
    
    struct FILED filed[1024];

    listFiles(path, filed);

    for(int i = 0 ; i < filecount; i++)
    {
        countthecodelines(&filed[i]);
        
        // debug
        /*fprintf(gpFile,"\n");
        fprintf(gpFile,"\tFile Name - %s\n", filed[i].filename);
        fprintf(gpFile,"\tFile      - %d\n", filed[i].file);
        fprintf(gpFile,"\tLines     - %d\n", filed[i].linescount);
        fprintf(gpFile,"\tPath      - %s\n", filed[i].path);
        fprintf(gpFile,"\n");*/
    }
    
    // debug
    /*fprintf(gpFile,"Expected File's Count - %d\n", filecount);
    fprintf(gpFile,"Total Code Lines - %d\n", totalcodelines);*/
}

int GetTotalCodeLinesCount(void)
{
    return totalcodelines;
}

#endif