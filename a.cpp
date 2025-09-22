#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <fstream>
#include <string>
#include <locale>
#include <functional>
#include <set>
using namespace std;
typedef long long ll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<pair<int,int>> vp;
typedef pair<int,int> pi;
typedef function<void(fstream&, ofstream&)> funciones;

map<char,char> cambiar = {
    {'j','i'},
    {'h','i'},
    {164,'n'},
    {'k','l'},
    {'u','v'},
    {'w','v'},
    {'y','z'}
};

set<int> signosEspeciales = {
    -95,
    46,
    33,
    63,
    32,
    44,
    59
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

void deleteSignosPuntuacion(fstream &file, ofstream &salida) {
    char caracter;
    while(file.get(caracter)){
        if(int(caracter) == -62){ 
            file.get(caracter);     
        }
        else if(signosEspeciales.find(int(caracter)) == signosEspeciales.end()) {
            salida << caracter;
        }
    }
}

map<char, int> frecuencias(fstream &file) {
    map<char, int> freq;
    char caracter;
    while(file.get(caracter)){
        if(caracter == '\n') continue;
        freq[caracter]++;
    }
    return freq;
}

map<string, vector<int>> kasiski(fstream &file, int k){
    map<string, vector<int>> kisoskiMap;
    string texto = "";
    char caracter;
    while(file.get(caracter)){
        if(isalpha(caracter)){
            texto += caracter;
        }
    }
    for(int i = 0; i + k - 1 < texto.size(); i++){
        string sub = texto.substr(i, k);
        kisoskiMap[sub].push_back(i);
    }
    return kisoskiMap;
}

void utf8(fstream &file) {
    char caracter;
    while(file.get(caracter)){
        cout << (int)caracter <<" " ;
    }
}

void insertarLetra(string palabra, int intervalo, fstream &file){
    ofstream salida("insertarPalabra.txt");
    char caracter;
    int contador = 0;
    int contadorGlobal = 0;
    while(file.get(caracter)){
        if(caracter == '\n'){
            salida << '\n';
            continue;
        } 
        if(contador == intervalo){
            contador = 0;
            contadorGlobal += palabra.size();
            salida << palabra;
        }
        salida << caracter;
        contadorGlobal++;
        contador++;
    }
    if(contadorGlobal % 4 != 0){
        for(int i = 0; i < 4 - (contadorGlobal % 4); i++){
            salida << 'X';
        }
    }
}


vector<funciones> fun = {sustituciones, eliminarTildes, toUpper, deleteSignosPuntuacion};

int main() {
    string ruta = "C:/Users/ERIK RAMOS/UNIVERSIDAD/2025-B/SEGURIDAD-COMPUTACION/Seguridad-Computacion-Lab2/";
    string inputPath = ruta + "input.txt";
    string finalOutputPath = ruta + "HERALDOSNEGROS_pre.txt";
    string basePath = ruta;
    string archivoEntrada = inputPath;
    for(size_t i = 0; i < fun.size(); i++) {
        string archivoSalida;
        
        if(i == fun.size() - 1) {
            archivoSalida = finalOutputPath; 
        } else {
            archivoSalida = basePath + "fase" + to_string(i + 1) + ".txt"; 
        }
        fstream entrada(archivoEntrada);
        ofstream salida(archivoSalida);
        fun[i](entrada, salida);
        entrada.close();
        salida.close();
        archivoEntrada = archivoSalida;
    }
    map<char, int> freq;
    fstream finalOutputFile(finalOutputPath);
    freq = frecuencias(finalOutputFile);
    for(auto &pair : freq) {
        cout << "'" << pair.first << "': " << pair.second << endl;
    }
    map<string, vector<int>> kasiskiMap;
    fstream finalOutputFile(finalOutputPath);
    kasiskiMap = kasiski(finalOutputFile, 3);
    for(auto &pair : kasiskiMap) {
        if(pair.second.size() > 1) {
            cout << "Substring: " << pair.first << " Positions: ";
            for(int pos : pair.second) {
                cout << pos << " ";
            }
            cout << "\nDistances: ";
            for(size_t i = 0; i < pair.second.size() - 1; i++) {
                for(size_t j = i + 1; j < pair.second.size(); j++) {
                    cout << (pair.second[j] - pair.second[i]) << " ";
                }
            }
            cout << "\n---" << endl;
        }
    }
    fstream finalOutputFile(finalOutputPath);
    utf8(finalOutputFile);
    insertarLetra("AQUI", 20, finalOutputFile);
    finalOutputFile.close();

    return 0;
}