#include<stdio.h>
#include<string.h>
#include<stdlib.h>
struct date
{
    int d,m,y;
};
struct event
{
    char event_name[100];
    int partic;
    struct date d1;
};
void view_event()
{
    FILE *fp;
    fp=fopen("data.txt","r");
    char ch;
    ch=fgetc(fp);
    while(ch!=EOF)
    {
        printf("%c",ch);
        ch=fgetc(fp);
    }
    fclose(fp);
}
void add_event()
{
    int i;
    FILE *fp;
    struct event e;
    printf("Enter name of event:");
    fgets(e.event_name,100,stdin);
    e.event_name[strcspn(e.event_name,"\n")]='\0';
    printf("Enter number of participants:");
    scanf("%d",&e.partic);
    printf("Enter date of event(DD MM YYYY):");
    scanf("%d%d%d",&e.d1.d,&e.d1.m,&e.d1.y);
    fp=fopen("data.txt","a");
    fprintf(fp,"%s|%d|%02d-%02d-%04d\n",e.event_name,e.partic,e.d1.d,e.d1.m,e.d1.y);
    fclose(fp);
    printf("\nNew Event Added!");
} 
void remove_event()
{
    FILE *fp,*temp;
    struct event e;
    int i, found=0;
    char file_name[100],name[100],line[500];
    printf("Enter name of event you want to remove");
    fgets(name,100,stdin);
    name[strcspn(name,"\n")]='\0';
    fp=fopen("data.txt","r");
    temp=fopen("temp.txt","w");
    while(fgets(line,sizeof(line),fp))
    {
        i=0;
        while((line[i]!='|')&&(line[i]!='\0'))
        {
            file_name[i]=line[i];
            i++;
        }
        file_name[i]='\0';
        if(strcmp(file_name,name)!=0)
        {
            fputs(line,temp);
        }
        else
        {
            found=1;
        }
    }
    fclose(fp);
    fclose(temp);
    if(found==1)
    {
        printf("\nEvent Removed!");
        remove("data.txt");
        rename("temp.txt","data.txt");
    }
    else
    {
        printf("\nEvent Not Found");
        remove("temp.txt");
    }
}
void modify_event()
{
    FILE *fp,*temp;
    char file_name[100],name[100],line[500];
    int found=0,i;
    struct event e;
    printf("Enter name of event you want to edit:");
    fgets(name,100,stdin);
    name[strcspn(name,"\n")]='\0';
    fp=fopen("data.txt","r");
    temp=fopen("temp.txt","w");
    while(fgets(line,sizeof(line),fp))
    {
        i=0;
        while((line[i]!='|')&&(line[i]!='\0'))
        {
            file_name[i]=line[i];
            i++;
        }
        file_name[i]='\0';
        if(strcmp(file_name,name)==0)
        {
            printf("Enter new name of event:");
            fgets(e.event_name,100,stdin);
            e.event_name[strcspn(e.event_name,"\n")]='\0';
            printf("Enter number of participants:");
            scanf("%d",&e.partic);
            printf("Enter date of event(DD MM YYYY):");
            scanf("%d%d%d",&e.d1.d,&e.d1.m,&e.d1.y);
            while(getchar()!='\n');
            fprintf(temp,"%s|%d|%02d-%02d-%04d\n",e.event_name,e.partic,e.d1.d,e.d1.m,e.d1.y);
            found=1;
        }
        else
        {
            fputs(line,temp);
        }
    }
    fclose(fp);
    fclose(temp);
    if(found==1)
    {
        printf("\nEvent Modified!");
        remove("data.txt");
        rename("temp.txt","data.txt");
    }
    else
    {
        remove("temp.txt");
        printf("\nEvent Not Found");
    }
}
void search_event()
{
    FILE *fp;
    struct event e;
    char file_name[100],name[100],line[500];
    int found=0,i;
    printf("Enter name of event you want to find:");
    fgets(name,100,stdin);
    name[strcspn(name,"\n")]='\0';
    fp=fopen("data.txt","r");
    while(fgets(line,sizeof(line),fp))
    {
        i=0;
        while((line[i]!='|')&&(line[i]!='\0'))
        {
            file_name[i]=line[i];
            i++;
        }
        file_name[i]='\0';
        if(strcmp(file_name,name)==0)
        {
            printf("Event found: %s",line);
            found=1;
        }
    }
    fclose(fp);
    if(found!=1)
    printf("\nEvent Not Found");
}
void main()
{
    int choice;
    char login[20]="studentid", pass[20]="password",login_id[20],passw[20];
    printf("Enter Login ID - ");
    fgets(login_id,20,stdin);
    login_id[strcspn(login_id, "\n")]='\0'; 
    printf("Enter Password - ");
    fgets(passw,20,stdin);
    passw[strcspn(passw,"\n")]='\0';
    if((strcmp(login,login_id)==0)&&(strcmp(pass,passw)==0))
    {
        printf("\n");
        printf("Welcome To Event Tracker Program!\n");
        do
        {
            printf("\n");
            printf("\nDROP DOWN MENU");
            printf("\nPress 1 to View Events");
            printf("\nPress 2 to Add Events");
            printf("\nPress 3 to Remove Events");
            printf("\nPress 4 to Modify Events");
            printf("\nPress 5 to Search Events");
            printf("\nPress 6 to Exit\n");
            scanf("%d",&choice);
            while(getchar()!='\n');
            switch(choice)
            {
                case(1):
                    view_event();
                    break;
                case(2):
                    add_event();
                    break;
                case(3):
                    remove_event();
                    break;
                case(4):
                    modify_event();
                    break;
                case(5):
                    search_event();
                    break;
                case(6):
                    printf("Program has been exited");
            }
        }while(choice!=6);    
    }
    else
    printf("Invalid Login ID or Password, Please Try Again.");
}