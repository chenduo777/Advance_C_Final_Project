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
    //建立並初始化路徑
    tDataPath* root = (tDataPath*)malloc(sizeof(tDataPath));
    strcpy(root->folder,"root");
    root->next = NULL;
    root->prev = NULL;
    root->Head=head;

    return root;
}

tDataHead* Create_Init_DataHead(char Name[]) {
    //建立並初始化Head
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

    if (head->next != NULL) {                         //若資料夾非空
        tDataTree* temp = head->next;
        tDataTree* prev=NULL;

        while (flag == 0) {                           
            prev = temp;                              //紀錄當前節點

            if (temp->Right != NULL) {                //若有右節點
                temp = temp->Right;                   //繼續走訪
            }else {                                   //若為空
                flag = 1;                             //設定旗標，跳出while
            }

            if (prev->parent == NULL) {     //若無父節點(此為第一筆資料)
                head->next = NULL;          //切斷與Head連結
            }else {                         //若有父節點
                prev->parent->Right = NULL; //切斷與前一節點之連結
            }

            if (prev->folder == 1) {                 //若為資料夾
                FolderSpaceFree(prev->Left);         //遞迴呼叫釋放內部空間
            }else {                                  //若為檔案
                SizeofRemaining += prev->size;       //加回釋放內容大小
                free(prev->content);                 //釋放content記憶體
            }
            SizeofRemaining += sizeof(tSaveFormat);  //加回結構大小
            free(prev);                              //釋放節點
        }
    }
    free(head);                                      //釋放Head
}

tDataTree* OPER_LoadDump(int *SizeOfPartition){
    FILE* fp;
    tDataTree *TreeRoot,*TreePrev;
    tDataPath *PathRoot=Create_Init_DataPath(NULL);   //路徑Stack
    tDataPath *PathCurr=PathRoot;                    
    struct stat st;
    char LoadFile[15];
    int first=1,Head=0;

    do{                                               //讀取檔案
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
    
    stat(LoadFile, &st);                                           //取得檔案大小
    fread(SizeOfPartition,sizeof(int),1,fp);
    SizeofRemaining=(*SizeOfPartition-sizeof(int));                //更新剩餘空間

    if(ftell(fp) >= st.st_size){                                   //表示未儲存資料
        return NULL;                                   
    }
 
    while(ftell(fp) < st.st_size){                                 //走訪所有資料
        tDataTree *TreeTemp=(tDataTree*)malloc(sizeof(tDataTree)); //配置空間
        tSaveFormat temp;                                          //儲存格式
        SizeofRemaining-=sizeof(tSaveFormat);
        fread(&temp, sizeof(tSaveFormat), 1, fp);                  //讀取當前節點

        strcpy(TreeTemp->FileName,temp.Name);
        TreeTemp->content=NULL;
        TreeTemp->folder=temp.folder;
        TreeTemp->size=temp.size;
        TreeTemp->Right=NULL;
        TreeTemp->Left=NULL;

        //--------------------------------------------------------------

        if(first){                                                 //第一筆
            TreeRoot=TreeTemp;
            TreeTemp->parent=NULL;
            first=0;
        }else{                                                      
            if(temp.first){                                        //下層第一筆
                tDataPath *PathTemp=PathCurr;                      //取得Head指標

                PathCurr->Head->next=TreeTemp;
                TreeTemp->parent=NULL;

                Del_DataPath(PathCurr);                            //pop stack
                PathCurr=PathCurr->prev;
                free(PathTemp);
            }else{ 
                TreePrev->Right=TreeTemp;                          //同層連結
                TreeTemp->parent=TreePrev;
            }
        }
  
        if(TreeTemp->folder==1){                                   //若為資料夾
            TreeTemp->Left=Create_Init_DataHead(TreeTemp->FileName);
            if(TreeTemp->size==-1){                                //空資料夾
                TreeTemp->Left->next=NULL;                         //無子節點
            }else{
                Add_DataPath(PathCurr,TreeTemp->FileName,TreeTemp->Left);
                PathCurr=PathCurr->next;                           //push stack
            }
        }else{                                                     //若為檔案
            char *content=(char*)malloc(temp.size);                //讀取內容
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

    fwrite(&SizeOfPartition,sizeof(int),1,fp);        //寫入大小資訊
    if(head->next==NULL){
        return;
    }

    while(flag == 0){                           
        tSaveFormat SaveTemp;       //Name[],folder?,first?,finish?,size?                           
        prev = temp;                                           //當前節點

        if(temp->Right != NULL){                               //若有右節點
            temp = temp->Right;                                //繼續走訪
        }else{                                                 //否則
            flag = 1;                                          //設定旗標
        }

        if(prev->folder == 1){                                 //若為資料夾
            strcpy(SaveTemp.Name,prev->FileName);
            SaveTemp.folder=1;
            SaveTemp.first=(prev->parent==NULL)?1:0;
            SaveTemp.finish=flag;

            if(prev->Left->next==NULL){                        //空資料夾
                SaveTemp.size=-1;
            }else{                                             //有內容
                SaveTemp.size=0;
                Add_DataPath(curr_Path,prev->FileName,prev->Left);
                curr_Path=curr_Path->next;                     //stack新增
            }
            fwrite(&SaveTemp,sizeof(tSaveFormat),1,fp);        //寫入
        }else{                                                 //若為檔案
            strcpy(SaveTemp.Name,prev->FileName);
            SaveTemp.folder=0;
            SaveTemp.first=(prev->parent==NULL)?1:0;
            SaveTemp.finish=flag;
            SaveTemp.size=prev->size;

            fwrite(&SaveTemp,sizeof(tSaveFormat),1,fp);        //寫入結構
            fwrite((void*)prev->content,prev->size,1,fp);      //寫入內容
            free(prev->content);                               //釋放內容記憶體
        }
        free(prev);                                            //釋放節點
        
        if(strcmp(curr_Path->folder,"root") && flag==1){       //退回上一層
            tDataPath *Path_temp=curr_Path;                    //釋放路徑節點

            temp=curr_Path->Head->next;                        
            Del_DataPath(curr_Path);
            curr_Path=curr_Path->prev;
            free(Path_temp);

            flag=0;                                            //繼續走訪
        }
    }   
    fclose(fp);                                                //關閉檔案
}

void OPER_ls(tDataHead* head) {
    if (head->next == NULL) {                              //空資料夾
        printf("\n");
        return;
    }
    tDataTree* temp = head->next;

    while (temp != NULL) {                                 //走訪
        if (temp->folder == 1) {                           //若為資料夾
            printf("\x1B[0;34m""%s ", temp->FileName);       //藍字
        }else {                                            //若為檔案
            printf("\x1B[0m""%s ", temp->FileName);          //白字
        }

        if (temp->Right == NULL) {                         //到底
            break;
        }
        temp = temp->Right;
    }
    printf("\n");
}

int OPER_cd(char target[],tDataPath *root,tDataPath *curr_Path){
    if(!strcmp("\0",target)){                    //防呆
        printf("Path Name cannot be empty!\n");
        return -1;
    }
    
    int exit=0;                                  
    tDataTree *temp;
    tDataHead *head=curr_Path->Head;

    
    if(!strcmp(target,"..")){                                           //回上層
        if(!strcmp(head->Name,"root")){                                 //若已在根目錄
            printf("already in the root\n");
        }else{                                   
            Del_DataPath(curr_Path);                                    //移除當前路徑
            return 0;                                                   //回傳0表示往上
        }
    }else{                                                              //往下層
        if (head->next != NULL) {
            temp = head->next;
            while(1){
                if((!strcmp(temp->FileName,target)) && temp->folder==1){//找到目標資料夾 
                    exit=1;                                             //表示成功
                    break;
                }
                if(temp->Right!=NULL){                                  //繼續尋找
                    temp=temp->Right;
                }else{
                    break;
                }
            }
        }
        if(exit==1){                                                    //若有找到
            Add_DataPath(curr_Path,temp->FileName,temp->Left);          //往下加路徑               
            return 1;                                                   //回傳1表示往下
        }
    }
    printf("Folder does not exist !\n");                                //查無此資料夾
    return -1;                                                          //回傳-1
}

void OPER_rm(tDataHead *head,char target[]){
    if(!strcmp("\0",target)){                           //防呆
        printf("File Name cannot be empty!\n");
        return;
    }

    int exit=0;
    tDataTree *temp;

    if (head->next != NULL) {
        temp = head->next;

        while(temp!=NULL)
        {                                               //尋找檔案
            if(!strcmp(temp->FileName,target) && temp->folder==0){    
                exit=1;                                 //找到
                break;
            }
            if(temp->Right!=NULL){                      //繼續找
                temp=temp->Right;
            }else{
                break;
            }
        }
    }
    if(exit==1){                                       //刪除
        if(temp->parent==NULL){                        //若為首位
            head->next = temp->Right;
        }else if(temp->Right==NULL){
            temp->parent->Right=NULL;
        }else{
            temp->parent->Right=temp->Right;
            temp->Right->parent=temp->parent;
        }
        SizeofRemaining+=sizeof(tSaveFormat);          //加回結構大小
        SizeofRemaining+=temp->size;                   //加回內容大小
        free(temp->content);                           //釋放記憶體
        free(temp);                                    //釋放節點
        return;
    }else{
        printf("File does not exist !\n");
        return;
    }
}

void OPER_mkdir(tDataHead *head,char target[]){
    if(!strcmp("\0",target)){                                 //防呆
        printf("Folder Name cannot be empty!\n");
        return;
    }
    if (SizeofRemaining < sizeof(tSaveFormat)) {              //空間不足
        printf("Not enough remaining space !\n");
        return;
    }
    
    tDataTree* new = (tDataTree*)malloc(sizeof(tDataTree));   //新建資料夾節點
    SizeofRemaining -= sizeof(tSaveFormat);                   //扣除空間

    strcpy(new->FileName, target);                            //設定名稱
    new->content = NULL;                                      //資料夾無內容
    new->folder = 1;                                          //標記為資料夾
    new->Left = Create_Init_DataHead(target);                 //初始化Head
    new->Right = NULL;                                        //無右節點
    new->size = 0;                                            //大小0

    if (head->next == NULL) {                                 //若為第一筆
        new->parent = NULL;                                   
        head->next = new;                                     
    }else{
        tDataTree* temp = head->next;            

        while ((temp->Right) != NULL) {                       //走訪到最後
            temp = temp->Right;
        }
        new->parent=temp;                                     //串接
        temp->Right = new;
    }
}

void OPER_rmdir(tDataHead *head,char target[]){
    if(!strcmp("\0",target)){                                  //防呆
        printf("Folder Name cannot be empty!\n");
        return;
    }

    int exit=0;
    tDataTree *temp;

    if (head->next != NULL) {
        temp = head->next;

        while(temp!=NULL)
        {                                                     //尋找目標
            if((!strcmp(temp->FileName,target)) && temp->folder==1){
                exit=1;                                       //找到
                break;
            }
            if(temp->Right!=NULL){                            //繼續
                temp=temp->Right;
            }else{
                break;
            }
        }
        if(exit==1){                                          //刪除
            if(temp->parent==NULL){                           
                head->next = temp->Right;
            }else if(temp->Right==NULL){
                temp->parent->Right=NULL;
            }else{
                temp->parent->Right=temp->Right;
                temp->Right->parent=temp->parent;
            }
            FolderSpaceFree(temp->Left);                      //遞迴刪除內部
            SizeofRemaining+=sizeof(tSaveFormat);               //加回空間
            free(temp);                                       //釋放
            return;
        }
    }
    printf("Folder does not exist !\n");
}

void OPER_put(tDataHead* head, char target[]) {
    if(!strcmp("\0",target)){                    //防呆
        printf("File Name connot be empty!\n");
        return;
    }

    int size;                                   //大小
    char* content;                              //內容
    struct stat st;                             //結構
    FILE* fp;                                   //檔案指標

    fp = fopen(target, "rb");                   //開檔
    if (fp == NULL) {                           //開檔失敗
        printf("failed to open file '%s'\n", target);
        return;
    }

    stat(target, &st);                          //取得大小
    size = st.st_size;

    if (SizeofRemaining < (sizeof(tSaveFormat)+size)) { //空間不足
        printf("Not enough remaining space !\n");
        fclose(fp);
        return;
    }

    content = (char*)malloc(size);              //配置記憶體
    fread(content, 1, size, fp);                //讀取
    fclose(fp);                                 //關檔

    // -----------------------------------------------------

    tDataTree* new = (tDataTree*)malloc(sizeof(tDataTree)); //新建檔案節點
    SizeofRemaining -= sizeof(tSaveFormat);                 //扣除屬性空間

    strcpy(new->FileName, target);               //設名稱
    new->content = content;                      //設內容
    new->folder = 0;                             //標記為檔案
    new->Left = NULL;                            //無子節點
    new->Right = NULL;                           //無右節點
    new->size = size;                            //設大小
    SizeofRemaining -= size;                     //扣除內容空間

    if (head->next == NULL) {                    //若為第一筆
        new->parent = NULL;                      
        head->next = new;                        
    }else{
        tDataTree* temp = head->next;            

        while ((temp->Right) != NULL) {          //串接至尾端
            temp = temp->Right;
        }
        new->parent=temp;                        
        temp->Right = new;
    }
}

void OPER_get(tDataHead* head, char target[]) {
    if(!strcmp("\0",target)){                           //防呆
        printf("File Name connot be empty!\n");
        return;
    }

    int exit=0;
    tDataTree *temp;

    if (head->next != NULL) {
        temp = head->next;

        while(temp!=NULL)
        {                                               //尋找
            if(!strcmp(temp->FileName,target) && temp->folder==0){    
                exit=1;                                 
                break;
            }
            if(temp->Right!=NULL){                      
                temp=temp->Right;
            }else{
                break;
            }
        }
    }
    if(exit==1){                                        //匯出檔案
        char* content=temp->content;       
        char FileName[20]="./Dump/";                    //存放於Dump
        strcat(FileName, target);                       //路徑

        #ifdef _WIN32                                  //FOR WINDOWS
        CreateDirectory("Dump", NULL);                  //建資料夾
        #else                                          //FOR LINUX
        if(opendir("Dump")==NULL){                      
            mkdir("Dump",0777);
        }
        #endif
        
        FILE *fp = fopen(FileName, "wb");              
        fwrite(content,sizeof(char),temp->size,fp);     //寫出
        fclose(fp);                                     
    }else{
        printf("File does not exist !\n");              //找不到
        return;
    }
}

void OPER_cat(tDataHead* head, char target[]) {
    if(!strcmp("\0",target)){                           //防呆
        printf("File Name connot be empty!\n");
        return;
    }

    int exit=0;
    tDataTree *temp;

    if (head->next != NULL) {
        temp = head->next;

        while(temp!=NULL)
        {                                               //尋找檔案
            if(!strcmp(temp->FileName,target) && temp->folder==0){    
                exit=1;                                 
                break;
            }
            if(temp->Right!=NULL){                      
                temp=temp->Right;
            }else{
                break;
            }
        }
    }
    if(exit==1){                                        //印出內容
        char* content=temp->content;                    
        for (int count = 0; count < temp->size; count++) {
            printf("%c", content[count]);               
        }
        printf("\n");
    }else{                                              //找不到
        printf("File does not exist !\n"); 
        return;
    }
}