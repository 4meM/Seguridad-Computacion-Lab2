#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <fstream>
#include <string>
#include <locale>
using namespace std;
typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<pair<int,int>> vp;
typedef pair<int,int> pi;

map<char,char> cambiar = {
    {'j','i'},
    {'h','i'},
    {164,'n'},
    {'k','l'},
    {'u','v'},
    {'w','v'},
    {'y','z'}
};

map<char,char> signosEspeciales{
    {-95,' '},  
    {-65,' '},
};

map<char,char> tildes{
    {-95,'a'},
    {-87,'e'},
    {-83,'i'},
    {-77,'o'},  
    {-70,'u'}, 
    {-127,'A'}, 
    {-119,'E'}, 
    {-115,'I'},
    {-109,'O'},
    {-102,'U'}, 
    {-79,'n'},
    {-111,'N'}, 
};

void sustituciones(fstream &file, ofstream &salida){

    char caracter;
    while(file.get(caracter)){
        if(cambiar.find(caracter)!= cambiar.end()){
            salida << cambiar[caracter];
        } 
        else{
            salida << caracter;
        }
    }
}


void eliminarTildes(fstream &file, ofstream &salida){
    char caracter;
    while(file.get(caracter)){
        if(int(caracter) == -61){ 
            file.get(caracter);
            if(tildes.find(caracter) != tildes.end()){
                salida << tildes[caracter];
            } 
        }
        else{
            salida << caracter;
        }
    }
}

void toUpper(fstream &file, ofstream &salida){
    char caracter;
    while(file.get(caracter)){
        salida << char(toupper(caracter));
    }
}

vector<> funciones = {sustituciones, eliminarTildes, toUpper};

int main() {
    fstream file1("C:/Users/RAMOS/UNIVERSIDAD/SEGURIDAD-COMPUTACION/input.txt");
    if (!file1) {
        cerr << "Error opening file for sustituciones" << '\n';
        return 1;
    }
    ofstream salida1("C:/Users/RAMOS/UNIVERSIDAD/SEGURIDAD-COMPUTACION/HERALDOSNEGROS_pre.txt");
    sustituciones(file1, salida1);
    salida1.close();
    file1.seekg(0, ios::beg);  

    file1.close();

}