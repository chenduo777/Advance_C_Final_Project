#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>     // For Linux
#endif

//----------------------------------------------------------------------------------

#include "data.h"

//----------------------------------------------------------------------------------

extern int SizeofRemaining;

//----------------------------------------------------------------------------------

tDataPath* Create_Init_DataPath(tDataHead *head) {
    //å»ºç??ä¸¦å??å§????è·¯å??
    tDataPath* root = (tDataPath*)malloc(sizeof(tDataPath));
    strcpy(root->folder,"root");
    root->next = NULL;
    root->prev = NULL;
    root->Head=head;

    return root;
}

tDataHead* Create_Init_DataHead(char Name[]) {
    //å»ºç??ä¸¦å??å§????Head
    tDataHead* head = (tDataHead*)malloc(sizeof(tDataHead));
    strcpy(head->Name,Name);
    head->next = NULL;

    return head;
}

void Add_DataPath(tDataPath* curr_Path,char target[],tDataHead *head) {
    tDataPath* new_path = (tDataPath*)malloc(sizeof(tDataPath));

    strcpy(new_path->folder,target);
    curr_Path->next = new_path;
    new_path->prev = curr_Path;
    new_path->Head=head;
}

void Del_DataPath(tDataPath *curr_Path){
    curr_Path->prev->next=NULL;
}

void FolderSpaceFree(tDataHead* head) {
    int flag = 0;

    if (head->next != NULL) {                         //??¥å????®é????§é??ç©?
        tDataTree* temp = head->next;
        tDataTree* prev=NULL;

        while (flag == 0) {                           
            prev = temp;                              //??²å????¶å??ç¯?é»?

            if (temp->Right != NULL) {                //??¥é??ç©?
                temp = temp->Right;                   //ç¹¼ç??èµ°è¨ª
            }else {                                   //??¥ç©º
                flag = 1;                             //??????æ¨?ï¼???«é?¢while
            }

            if (prev->parent == NULL) {     //??¥ç?¶å??ç¯?é»???¡å??ç¯?é»?(??³ç?¶å??ç¯?é»???ºå????®é????§ç¬¬ä¸?ç­?è³????)
                head->next = NULL;          //??·é??Head???çµ?
            }else {                         //??¥é??å­???®é????§ç¬¬ä¸?ç­?è³????
                prev->parent->Right = NULL; //??·é????????ä¸?è³????ä¹????çµ?
            }

            if (prev->folder == 1) {                 //??¥ç?¶å??ç¯?é»???ºè?????å¤?
                FolderSpaceFree(prev->Left);         //ç¹¼ç?????è¿´è©²å­???®é????§è?????ç¯?é»?
            }else {                                  //??¥ç?¶å??ç¯?é»???ºæ??æ¡?
                SizeofRemaining += prev->size;       //??©é??ç©ºé??'??????'content??§å®¹å¤§å??
                free(prev->content);                 //?????¾content??§å®¹ç©ºé??
            }
            SizeofRemaining += sizeof(tSaveFormat);  //??©é??ç©ºé??'??????'çµ?æ§?å¤§å??
            free(prev);                              //?????¾è?????ç¯?é»?ç©ºé??
        }
    }
    free(head);                                      //?????¾Headçµ?æ§?ç©ºé??
}

tDataTree* OPER_LoadDump(int *SizeOfPartition){
    FILE* fp;
    tDataTree *TreeRoot,*TreePrev;
    tDataPath *PathRoot=Create_Init_DataPath(NULL);   //è³????å¤¾stack
    tDataPath *PathCurr=PathRoot;                    
    struct stat st;
    char LoadFile[15];
    int first=1,Head=0;

    do{                                               //è®????æª?æ¡?
        printf("Load Flie Name:");
        scanf("%s", LoadFile);

        fp = fopen(LoadFile, "rb");
        if (fp == NULL) {
            printf("failed to open the file.\n");
        }
        else {
            printf("Load Success.\n");
        }
    }while(fp == NULL);
    
    stat(LoadFile, &st);                                           //??²å??æª?æ¡?å¤§å??(Byte)
    fread(SizeOfPartition,sizeof(int),1,fp);
    SizeofRemaining=(*SizeOfPartition-sizeof(int));                //??´æ?°è?³è?????

    if(ftell(fp) >= st.st_size){                                   //è¡¨ç¤ºçµ?æ§???§ç?¡è?????
        return NULL;                                   
    }
 
    while(ftell(fp) < st.st_size){                                 //??¤æ?·æ??æ¡?çµ?å°?
        tDataTree *TreeTemp=(tDataTree*)malloc(sizeof(tDataTree)); //????????°å??æ¨¹ç??çµ?æ§?
        tSaveFormat temp;                                          //??²å??çµ?æ§?
        SizeofRemaining-=sizeof(tSaveFormat);
        fread(&temp, sizeof(tSaveFormat), 1, fp);                  //è®????ä¸??????²å??ç¯?é»?

        strcpy(TreeTemp->FileName,temp.Name);
        TreeTemp->content=NULL;
        TreeTemp->folder=temp.folder;
        TreeTemp->size=temp.size;
        TreeTemp->Right=NULL;
        TreeTemp->Left=NULL;

        //--------------------------------------------------------------

        if(first){                                                 //æª?æ¡???§é?????ç¯?é»???ºroot
            TreeRoot=TreeTemp;
            TreeTemp->parent=NULL;
            first=0;
        }else{                                                      
            if(temp.first){                                        //??¥è???????ºé?????æª?æ¡?ï¼?è¡¨ç¤º??ºå????®é??
                tDataPath *PathTemp=PathCurr;                      //å¾?stack??§ç?²å??Headè³?è¨?

                PathCurr->Head->next=TreeTemp;
                TreeTemp->parent=NULL;

                Del_DataPath(PathCurr);                            //pop stack
                PathCurr=PathCurr->prev;
                free(PathTemp);
            }else{ 
                TreePrev->Right=TreeTemp;                          //??¥é??é¦?ç¯?é»?ï¼?????????????çµ?
                TreeTemp->parent=TreePrev;
            }
        }
  
        if(TreeTemp->folder==1){                                   //??ºè?????å¤?
            TreeTemp->Left=Create_Init_DataHead(TreeTemp->FileName);
            if(TreeTemp->size==-1){                                //-1 å­???®é????§ç?¡æ??æ¡?
                TreeTemp->Left->next=NULL;                         //å­???®é??è¨­ç?ºNULL
            }else{
                Add_DataPath(PathCurr,TreeTemp->FileName,TreeTemp->Left);
                PathCurr=PathCurr->next;                           //push stack
            }
        }else{                                                     //??ºæ??æ¡?ç¯?é»?
            char *content=(char*)malloc(temp.size);                //ç¹¼ç??è®????æª?æ¡?
            SizeofRemaining-=temp.size;
            fread(content,temp.size,1,fp);
            TreeTemp->content=content;
        }
        TreePrev=TreeTemp;
    }
    return TreeRoot;
}

void OPER_SaveDump(tDataHead *head,int SizeOfPartition,tDataPath *root){
    tDataPath *curr_Path=root;                 
    tDataTree *temp=head->next, *prev;
    int flag=0;                              
    FILE *fp = fopen("my_fs.dump", "wb");

    fwrite(&SizeOfPartition,sizeof(int),1,fp);        //??²å??å¤§å??è³?è¨?
    if(head->next==NULL){
        return;
    }

    while(flag == 0){                           
        tSaveFormat SaveTemp;       //Name[],folder?,first?,finish?,size?                           
        prev = temp;                                           //??²å????¶å??ç¯?é»?

        if(temp->Right != NULL){                               //??¥é??ç©?
            temp = temp->Right;                                 //ç¹¼ç??èµ°è¨ª
        }else{                                                 //??¥ç©º
            flag = 1;                                           //??????æ¨?ï¼???«é?¢while
        }

        if(prev->folder == 1){                                 //??¥ç?¶å??ç¯?é»???ºè?????å¤?
            strcpy(SaveTemp.Name,prev->FileName);
            SaveTemp.folder=1;
            SaveTemp.first=(prev->parent==NULL)?1:0;
            SaveTemp.finish=flag;

            if(prev->Left->next==NULL){                        //??¹æ?????:??ºç©º
                SaveTemp.size=-1;
            }else{                                             //???ç©?
                SaveTemp.size=0;
                Add_DataPath(curr_Path,prev->FileName,prev->Left);
                curr_Path=curr_Path->next;                     //stackä½????
            }
            fwrite(&SaveTemp,sizeof(tSaveFormat),1,fp);        //æª?æ¡?å¯«å??
        }else{                                                 //??¥ç?¶å??ç¯?é»???ºæ??æ¡?
            strcpy(SaveTemp.Name,prev->FileName);
            SaveTemp.folder=0;
            SaveTemp.first=(prev->parent==NULL)?1:0;
            SaveTemp.finish=flag;
            SaveTemp.size=prev->size;

            fwrite(&SaveTemp,sizeof(tSaveFormat),1,fp);        //çµ?æ§?å¯«å??
            fwrite((void*)prev->content,prev->size,1,fp);      //æª?æ¡?å¯«å??
            free(prev->content);                               //?????¾content??§å®¹ç©ºé??
        }
        free(prev);                                            //?????¾è?????ç¯?é»?ç©ºé??
        
        if(strcmp(curr_Path->folder,"root") && flag==1){       //??¥æ·±åº¦èµ°è¨ªå?????
            tDataPath *Path_temp=curr_Path;                    //ä½?stackä»????è³????å¤¾ç??é»?

            temp=curr_Path->Head->next;                        
            Del_DataPath(curr_Path);
            curr_Path=curr_Path->prev;
            free(Path_temp);

            flag=0;                                            //ç¹¼ç??èµ°è¨ª
        }
    }   
    fclose(fp);                                                //??????æª?æ¡????æ¨?
}

void OPER_ls(tDataHead* head) {
    if (head->next == NULL) {                              //Head->next??ºNULLè¡¨ç¤ºè©²è·¯å¾???ºç©º
        printf("\n");
        return;
    }
    tDataTree* temp = head->next;

    while (temp != NULL) {                                 //èµ°è¨ªç¯?é»?
        if (temp->folder == 1) {                           //????????ºè?????å¤?
            printf("\x1B[0;34m""%s ", temp->FileName);       //?????²å?????
        }else {                                            //?????????è³????å¤?
            printf("\x1B[0m""%s ", temp->FileName);          //é»???²å?????
        }

        if (temp->Right == NULL) {                         //èµ°è¨ªå®????
            break;
        }
        temp = temp->Right;
    }
    printf("\n");
}

int OPER_cd(char target[],tDataPath *root,tDataPath *curr_Path){
    if(!strcmp("\0",target)){                    //è¼¸å?¥ä????®æ??è·¯å??"???ç¨?"ä¸???¯ç?ºç©º
        printf("Path Name cannot be empty!\n");
        return -1;
    }
    
    int exit=0;                                  
    tDataTree *temp;
    tDataHead *head=curr_Path->Head;

    
    if(!strcmp(target,"..")){                                           //å¾?ä¸?å±?
        if(!strcmp(head->Name,"root")){                                 //ä½¿ç?¨Headç¢ºè????¯å?¦å·²??¨æ?¹ç?®é??
            printf("already in the root\n");
        }else{                                   
            Del_DataPath(curr_Path);                                    //??¥å?¦ï?????ä½¿ç?¨å?¯ç??å¼?ç§»é?¤DataPath??????
            return 0;                                                   //0è¡¨ç¤ºè·¯å??å¾?ä¸?å±?
        }
    }else{                                                              //å¾?ä¸?å±?
        if (head->next != NULL) {
            temp = head->next;
            while(1){
                if((!strcmp(temp->FileName,target)) && temp->folder==1){//å°???¾å????®é?? 
                    exit=1;                                             //??¾å?°ç?®æ??è³????å¤?
                    break;
                }
                if(temp->Right!=NULL){                                  //???ç©ºï??ç¹¼ç?????å°?
                    temp=temp->Right;
                }else{
                    break;
                }
            }
        }
        if(exit==1){                                                    //å­???¨å????®é??
            Add_DataPath(curr_Path,temp->FileName,temp->Left);          //æ·»å??è·¯å??               
            return 1;                                                   //1è¡¨ç¤ºè·¯å??å¾?ä¸?èµ?
        }
    }
    printf("Folder does not exist !\n");                                //??¾ä????°ç?®æ??è³????å¤?
    return -1;                                                          //-1è¡¨ç¤ºå¤±æ??
}

void OPER_rm(tDataHead *head,char target[]){
    if(!strcmp("\0",target)){                           //è¼¸å?¥ä????®æ??æª?æ¡?"???ç¨?"ä¸???¯ç?ºç©º
        printf("File Name cannot be empty!\n");
        return;
    }

    int exit=0;
    tDataTree *temp;

    if (head->next != NULL) {
        temp = head->next;

        while(temp!=NULL)
        {                                               //å°???¾ç?®æ??æª?æ¡?
            if(!strcmp(temp->FileName,target) && temp->folder==0){    
                exit=1;                                 //??¾å??
                break;
            }
            if(temp->Right!=NULL){                      //???ç©ºï??ç¹¼ç?????å°?
                temp=temp->Right;
            }else{
                break;
            }
        }
    }
    if(exit==1){                                       //??®æ??æª?æ¡?å­????
        if(temp->parent==NULL){                        //?????????çµ?
            head->next = temp->Right;
        }else if(temp->Right==NULL){
            temp->parent->Right=NULL;
        }else{
            temp->parent->Right=temp->Right;
            temp->Right->parent=temp->parent;
        }
        SizeofRemaining+=sizeof(tSaveFormat);          //??©é??ç©ºé??'??²å??'çµ?æ§?å¤§å??
        SizeofRemaining+=temp->size;                   //??©é??ç©ºé??'??????'content??§å®¹å¤§å??
        free(temp->content);                           //?????¾content??§å®¹ç©ºé??
        free(temp);                                    //?????¾ç??æ§?ç©ºé??
        return;
    }else{
        printf("File does not exist !\n");
        return;
    }
}

void OPER_mkdir(tDataHead *head,char target[]){
    if(!strcmp("\0",target)){                                 //è¼¸å?¥ä????®æ??æª?æ¡?"???ç¨?"ä¸???¯ç?ºç©º
        printf("Folder Name cannot be empty!\n");
        return;
    }
    if (SizeofRemaining < sizeof(tSaveFormat)) {              //??¥å¤§??¼å?©é??ç©ºé????¡æ???????¾å??
        printf("Not enough remaining space !\n");
        return;
    }
    
    tDataTree* new = (tDataTree*)malloc(sizeof(tDataTree));   //??????å­????(æ¨¹ç??è³????ç¯?é»?)
    SizeofRemaining -= sizeof(tSaveFormat);                   //??©é??ç©ºé??'æ¸????'çµ?æ§?å¤§å??

    strcpy(new->FileName, target);                            //è³????å¤¾å??ç¨?
    new->content = NULL;                                      //å°?è³???????æ¨???ºNULL
    new->folder = 1;                                          //??¯è?????å¤?
    new->Left = Create_Init_DataHead(target);                 //å­????å±¤å»ºç«?ä¸¦å??å§????Head"folder"
    new->Right = NULL;                                        //??????å±¤é??è¨­ç?ºNULL
    new->size = 0;                                            //contentä¹?è³????å¤§å??

    if (head->next == NULL) {                                 //Head??ºç©º=>æ­¤æ??æ¡???ºè©²??®é??ä¹?ç¬¬ä?????æª?æ¡?
        new->parent = NULL;                                   //æ­¤ç??é»???¡å??ä¸?ç¯?é»?
        head->next = new;                                     //å°?Haed??????æ­¤ç??é»?
    }else{
        tDataTree* temp = head->next;            

        while ((temp->Right) != NULL) {                       //èµ°è¨ª??³æ??å¾?ä¸?ç¯?é»?ä½?ç½?
            temp = temp->Right;
        }
        new->parent=temp;                                     //??????å¾?ä¸?ç¯?é»?å»ºç???????????çµ?
        temp->Right = new;
    }
}

void OPER_rmdir(tDataHead *head,char target[]){
    if(!strcmp("\0",target)){                                  //è¼¸å?¥ä??è³????å¤?"???ç¨?"ä¸???¯ç?ºç©º
        printf("Folder Name cannot be empty!\n");
        return;
    }

    int exit=0;
    tDataTree *temp;

    if (head->next != NULL) {
        temp = head->next;

        while(temp!=NULL)
        {                                                     //å°???¾ç?®æ??å­???®é??
            if((!strcmp(temp->FileName,target)) && temp->folder==1){
                exit=1;                                       //??¾å??
                break;
            }
            if(temp->Right!=NULL){                            //???ç©ºï??ç¹¼ç?????å°?
                temp=temp->Right;
            }else{
                break;
            }
        }
        if(exit==1){                                          //??®æ??å­???®é??å­????
            if(temp->parent==NULL){                           //??????æ¨¹ç??çµ?æ§????çµ?
                head->next = temp->Right;
            }else if(temp->Right==NULL){
                temp->parent->Right=NULL;
            }else{
                temp->parent->Right=temp->Right;
                temp->Right->parent=temp->parent;
            }
            FolderSpaceFree(temp->Left);                      //ä½¿ç?¨é???????????å­???®é????§å?©é??æª?æ¡?
            SizeofRemaining+=sizeof(tSaveFormat);               //??©é??ç©ºé??'??????'çµ?æ§?å¤§å??
            free(temp);                                       //?????¾ç??æ§?
            return;
        }
    }
    printf("Folder does not exist !\n");
}

void OPER_put(tDataHead* head, char target[]) {
    if(!strcmp("\0",target)){                    //è¼¸å?¥ä????®æ??æª?æ¡?"???ç¨?"ä¸???¯ç?ºç©º
        printf("File Name connot be empty!\n");
        return;
    }

    int size;                                   //æª?æ¡?å¤§å??
    char* content;                              //æª?æ¡???§å®¹å­???¾æ??æ¨?
    struct stat st;                             //<sys/stat.h>??²å?????ä»¶ç?????
    FILE* fp;                                   //è³???????æ¨?

    fp = fopen(target, "rb");                   //ä½¿ç?¨ä????²å?¶æ?¼å????????
    if (fp == NULL) {                           //??¥ç?ºç©ºè¡¨ç¤ºæª?æ¡?ä¸?å­????
        printf("failed to open file '%s'\n", target);
        return;
    }

    stat(target, &st);                          //??²å??æª?æ¡?å¤§å??(Byte)
    size = st.st_size;

    if (SizeofRemaining < (sizeof(tSaveFormat)+size)) { //??¥å¤§??¼å?©é??ç©ºé????¡æ???????¾å??
        printf("Not enough remaining space !\n");
        fclose(fp);
        return;
    }

    content = (char*)malloc(size);              //?????????ç½®å?????ç©ºé??å¤§å??å­???¾è?????
    fread(content, 1, size, fp);                //ä½¿ç?¨å?½æ?¸å??å¤???¨æ??æ¡?è¤?è£½é?²è????¶é??
    fclose(fp);                                 //??????æª?æ¡?

    // -----------------------------------------------------

    tDataTree* new = (tDataTree*)malloc(sizeof(tDataTree)); //??????å­????(æ¨¹ç??è³????ç¯?é»?)
    SizeofRemaining -= sizeof(tSaveFormat);                 //??©é??ç©ºé??'??²å??'çµ?æ§?å¤§å??

    strcpy(new->FileName, target);               //æª?æ¡????ç¨?
    new->content = content;                      //å°?è³???????æ¨???????????????¬ç§»??³è????¶é??ä¹?ä½?ç½?
    new->folder = 0;                             //???è³????å¤?
    new->Left = NULL;                            //??¡å?????å±?
    new->Right = NULL;                           //??????å±¤é??è¨­ç?ºNULL
    new->size = size;                            //??²å??contentä¹?è³????å¤§å??
    SizeofRemaining -= size;                     //??©é??ç©ºé??'æ¸????' content??§å®¹å¤§å??

    if (head->next == NULL) {                    //Head??ºç©º=>æ­¤æ??æ¡???ºè©²??®é??ä¹?ç¬¬ä?????æª?æ¡?
        new->parent = NULL;                      //æ­¤ç??é»???¡å??ä¸?ç¯?é»?
        head->next = new;                        //å°?Haed??????æ­¤ç??é»?
    }else{
        tDataTree* temp = head->next;            

        while ((temp->Right) != NULL) {          //èµ°è¨ª??³æ??å¾?ä¸?ç¯?é»?ä½?ç½?
            temp = temp->Right;
        }
        new->parent=temp;                        //??????å¾?ä¸?ç¯?é»?å»ºç???????????çµ?
        temp->Right = new;
    }
}

void OPER_get(tDataHead* head, char target[]) {
    if(!strcmp("\0",target)){                           //è¼¸å?¥ä??æª?æ¡?"???ç¨?"ä¸???¯ç?ºç©º
        printf("File Name connot be empty!\n");
        return;
    }

    int exit=0;
    tDataTree *temp;

    if (head->next != NULL) {
        temp = head->next;

        while(temp!=NULL)
        {                                               //å°???¾ç?®æ??æª?æ¡?
            if(!strcmp(temp->FileName,target) && temp->folder==0){    
                exit=1;                                 //??¾å??
                break;
            }
            if(temp->Right!=NULL){                      //???ç©ºï??ç¹¼ç?????å°?
                temp=temp->Right;
            }else{
                break;
            }
        }
    }
    if(exit==1){                                        //??®æ??æª?æ¡?å­????
        char* content=temp->content;       
        char FileName[20]="./Dump/";                    //è·¯å?????ç¨?
        strcat(FileName, target);                       //è·¯å?????ç¨?+æª?æ¡????ç¨?

        #ifdef _WIN32                                  //FOR WINDOWS
        CreateDirectory("Dump", NULL);                  //??µå»ºDumpå­???®é??
        #else                                          //FOR LINUX
        if(opendir("Dump")==NULL){                      //'\Dump'å­???¨è????? 
            mkdir("Dump",0777);
        }
        #endif
        
        FILE *fp = fopen(FileName, "wb");              
        fwrite(content,sizeof(char),temp->size,fp);     //æª?æ¡?å¯«å??
        fclose(fp);                                     //??????æª?æ¡????æ¨?
    }else{
        printf("File does not exist !\n");              //??®æ??æª?æ¡?ä¸?å­????
        return;
    }
}

void OPER_cat(tDataHead* head, char target[]) {
    if(!strcmp("\0",target)){                           //è¼¸å?¥ä??æª?æ¡?æª?æ¡?"???ç¨?"ä¸???¯ç?ºç©º
        printf("File Name connot be empty!\n");
        return;
    }

    int exit=0;
    tDataTree *temp;

    if (head->next != NULL) {
        temp = head->next;

        while(temp!=NULL)
        {                                               //å°???¾ç?®æ??æª?æ¡?
            if(!strcmp(temp->FileName,target) && temp->folder==0){    
                exit=1;                                 //??¾å??
                break;
            }
            if(temp->Right!=NULL){                      //???ç©ºï??ç¹¼ç?????å°?
                temp=temp->Right;
            }else{
                break;
            }
        }
    }
    if(exit==1){                                        //??®æ??æª?æ¡?å­????
        char* content=temp->content;                    //ç´¢å????³æ??æ¡?ä½?ç½?
        for (int count = 0; count < temp->size; count++) {
            printf("%c", content[count]);               //è¼¸å??
        }
        printf("\n");
    }else{                                              //??®æ??æª?æ¡?ä¸?å­????
        printf("File does not exist !\n"); 
        return;
    }
}