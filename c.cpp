#include <cerrno>
#include<iostream>
#include <stdlib.h>
#include<string>
#include<cstdlib>
using namespace std;

enum enlevel { easy = 1 , medueim = 2 , hard = 3 , mix = 4 };
enum enoperation { add = 1 , sub = 2 , mul = 3 , divid = 4 , all = 5 };

struct stinfo 
{
    float numberofround;
    enlevel questionslevel ;
    enoperation operationtype ;
    float numberofright;
    float numbreofwrong;
};

float askround ( )
{
    float num =0 ; 
    cout<<"Enter how many time do you want to play : "<<endl;
    do  
    {
        cin >>num;
    }
    while ( num < 0 );
    return num ;
}

int random ( int from , int to )
{
    int number = rand() % ( to - from + 1 ) + from ;
    return number ;
}

enoperation operationtype ( )
{
    float num =0;
    do 
    {
        cout<<"Enter the operation type [1] add , [2] sub , [3] mul , [4] divid , [5] all of them : "<<endl;
        cin>>num;
    }
   while ( num != 1 && num != 2 && num != 3 && num != 4 && num != 5 );
   return enoperation(num); 
}
enoperation turnmix ( enoperation &operaton , stinfo info )
{
    if ( operaton==enoperation::all )
    {
        operaton =  enoperation(random(1, 4));
    }
    return enoperation(operaton);
}

enlevel operatoinlevel ()
{
    float num=0 ; 
    do  
    {
        cout<<"Enter the operation level [1] easy , [2] medium , [3] hard , [4] mix : "<<endl;
        cin>>num;
    }
    while ( num != 1 && num != 2 && num != 3 && num != 4 );
    return enlevel(num);
}

void towrandom ( float &num1 , float &num2 , enlevel level  )
{
    switch( level )
    {
        case enlevel::easy : 
        {
            num1 = random(0, 10);
            num2 = random(0, 10);
            break;
        }
        case enlevel::medueim : 
        {
            num1 = random(10, 20);
            num2 = random(10, 20);
            break;
        }
        case enlevel::hard : 
        {
            num1 = random(20, 30);
            num2 = random(20, 30);
            break;
        }
        case enlevel::mix :
        {
            num1 = random(0, 30);
            num2 = random(0, 30);
            break;
        }
    }
}

float operationtype ( float num1 , float num2 , enoperation operaton )
{
    float sum=0;
    switch ( operaton )
    {
        case enoperation::add : 
        {
            return sum = num1 + num2 ;
            break;
        }
        case enoperation::sub : 
        {
            return sum = num1 - num2 ;
            break;
        }
        case enoperation::mul :
        { 
            return sum = num1 * num2 ;
            break;
        }
        case enoperation::divid : 
        {
            if ( num1 > num2 )
            {
                return sum = num1/num2;
                break;
            }
            else  
            {
                return sum =0;
                break;
            }
        }
    }
    return sum = -1;
}

string turnoperation ( string turn , enoperation operation )
{
    if ( operation == enoperation::add)
    {
        return "+";
    }
    else if (operation == enoperation::sub )
    {
        return "-";
    }
    else if ( operation == enoperation::divid )
    {
        return "/";
    }
    else if ( operation == enoperation::mul )
    {
        return "*";
    }
    return "?";
    
}


void happen ( float num , enoperation operation , float num1 , float num2 , float &win , float &lose )
{
    if ( num == operationtype(num1 , num2 , operation ) )
    {
        cout<<"         "<<"___ Good Job ___"<<endl;
        _beep(2000, 200);
        system("color 2f" );
        win++;
    }
    else  
    {
        cout<<"         "<<"___ Good Job ___"<<endl;
        system("color 4f ");
        lose++;
    }
}

void print ( stinfo info )
{
    cout<<"         "<<"____"<<"The Final Result ____"<<endl;
    cout<<"You get "<< info.numberofright <<" right "<<endl;
    cout<<"You get "<<info.numbreofwrong <<" wrong "<<endl;
    cout<<"You choos level "<<info.questionslevel<<endl;
    cout<<"You choos operation type "<<info.operationtype<<endl;
    cout<<"You play for  ["<<info.numberofround<<"] rounds "<<endl;

}

void winnerorloser ( stinfo info )
{
    if ( info.numberofright > info.numbreofwrong )
    {
        cout<<"Wow you are briliant :-) "<<endl;
        system("color bf");
    }
    else  
    {
        cout<<"Sorry you kind of donkey :-) "<<endl;
        system("color cf ");
    }
}

void everything ( float num , enlevel level , enoperation operation , float num1 , float num2 , stinfo info , float win , float lose )
{
    info.numberofround = askround();
    info.operationtype = operationtype();
    info.questionslevel = operatoinlevel();

    for ( float i =0; i < info.numberofround ; i++ )
    {
        cout<<"         "<<"___Round ["<<i+1<<"] ___"<<endl;
        string turn = "";
        turnmix(info.operationtype , info);
        towrandom(num1, num2, info.questionslevel);
        operationtype(num1, num2, operation);
        cout<<num1<<endl;
        cout<<turnoperation(turn, info.operationtype )<<endl;;
        cout<<num2<<endl;
        cout<<"________________________"<<endl;
        cout<<"Enter the result :  ";
        cin>>num;
        happen(num, info.operationtype, num1, num2 , win , lose);
    }

    info.numbreofwrong = lose ;
    info.numberofright = win;

    winnerorloser(info);
    cout<<endl;
    cout<<"___________________________"<<endl;
    print( info );

}

string playagain ( string hi )
{
    do  
    {
        cout<<"Enter yes if you want to play again and no fro not : "<<endl;
        cin>>hi;
    }    
    while ( hi != "yes" && hi != "no" );

    return hi;
}

float restartgame ( string hi , stinfo info )
{
    if ( playagain(hi) == "yes" )
    {
        system("cls");
        system("color 0f" );

        info.numberofright=0;
        info.numbreofwrong=0;
        info.numberofround=0;

        return 1;
    }
    else  
    {
        cout<<"     ___  [ End of the game ] ___"<<endl;
        return 0;
    }
}

void startgame ()
{
    float num=0;
    float num1=0;
    float num2=0;
    string hi;
    stinfo info;
    enlevel level;
    enoperation operation ;
    float win=0,lose=0;

    do 
    {
        everything(num, level, operation, num1, num2, info, win, lose);
    }
    while ( restartgame(hi, info) == 1 );
}

int main()
{
    srand((unsigned) time (NULL));

    startgame();
}