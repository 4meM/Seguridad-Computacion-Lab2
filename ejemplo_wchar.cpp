#include <iostream>
#include <fstream>
#include <map>
#include <locale>
using namespace std;

// Ejemplo alternativo con wchar_t
map<wchar_t,wchar_t> cambiarW = {
    {L'j', L'i'},
    {L'h', L'i'},
    {L'ñ', L'n'},
    {L'k', L'l'},
    {L'u', L'v'},
    {L'w', L'v'},
    {L'y', L'z'}
};

void sustitucionesW(wifstream &file){
    wchar_t caracter;
    while(file.get(caracter)){
        if(cambiarW.find(caracter) != cambiarW.end()){
            wcout << cambiarW[caracter];
        } else {
            wcout << caracter;
        }
    }
}
