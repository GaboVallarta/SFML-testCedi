#include "Personaje.hpp"
#include "Armas.hpp"
#include "Plataformas.hpp"
#include "Obstaculos.hpp"
#include "enemigo.hpp"
#include "Boss.hpp"
#include "back.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>

Personaje::Personaje(int vida){


    if(!espejo.loadFromFile("assets/soldadoespejo.png"))
    {
        std::cout << "Error al cargar imagen" << std::endl;
    }
    espejo.setRepeated(true);

    this->actualTexture.setTexture(espejo);
    this->actualTexture.setTextureRect(IntRect(18,17,13,17));
    this->actualTexture.scale(4,4);
    // animaciones.push_back(this->actualTexture);


    if(!stmTexture.loadFromFile("assets/soldadoMejorado.png"))
    {
        std::cout << "Error al cargar imagen" << std::endl;
    }
    stmTexture.setRepeated(true);

    this->actualTexture.setTexture(stmTexture);
    this->actualTexture.setTextureRect(IntRect(30,20,13,17));
    

    
    // animaciones.push_back(actualTexture);
    //this->actualTexture.setScale(-1,1);
    
    
    this->vida=vida;
    this->salto=true; // puede saltar
    this->contSalto=0;
    this->siguienteS=true;
    this->tatekieto=false;
    this->pistola= new LanzaGuizantes(this->actualTexture.getPosition());
    this->contRecarga=0;
    this->vista.x=1;
    this->muerto=false;
    this->boss=false;
   this->doblesalto=0;
   this->puntaje=0;
    
    
}

void Personaje::update(int &x, int y/*, int danio, bool piso*/, Fondo &paisaje){
    
    if((this->actualTexture.getPosition().x<225 && (x==1|| x==3) || (paisaje.getA()>=9500 && this->actualTexture.getPosition().x<450 && x==1  ))){
        this->actualTexture.setPosition(this->actualTexture.getPosition().x+x,this->actualTexture.getPosition().y);
        int x2=0;
      
        if(paisaje.getA()>=9500){
            this->boss=true;
        }
        

        
        
        

    }else {
        if(this->actualTexture.getPosition().x>=225 && (x==1|| x==3) && paisaje.getA()<9500 ){
            
            paisaje.desplaza(x);
           
            
           
            
            
            
        }
    }
    if(this->actualTexture.getPosition().x>0 && (x==-1||x==-3) ){
        this->actualTexture.setPosition(this->actualTexture.getPosition().x+x,this->actualTexture.getPosition().y);
        int x2=0;
       
        
        
        
    }else{
        if(this->actualTexture.getPosition().x<=0 && (x==-1|| x==-3) && paisaje.getA()>0 && !boss){
            paisaje.desplaza(x);
            
           
        }
    }
    if(this->actualTexture.getPosition().y<401 /*&& piso==false*/){
        this->actualTexture.setPosition(this->actualTexture.getPosition().x,this->actualTexture.getPosition().y+y);
    }
    if(this->pistola!=nullptr){

    }
    
    //this->actualTexture.setPosition(this->actualTexture.getPosition().x+x,this->actualTexture.getPosition().y+y);
   

   if(this->pistola!=nullptr)this->pistola->update(this->actualTexture.getPosition(), x, y, this->vista,paisaje.getA());
   if(this->vida==0)this->muerto=true;
}

void Personaje::drawTo(RenderWindow &window){
    window.draw(this->actualTexture);
}



void Personaje::shot(Vector2f inicio, int ultima){
    // Bala* disparo=new Bala(10,inicio);
    // acumulados.push_back(disparo);
    
    if(vista.x==0 && vista.y==0) vista.x=ultima;
    if(pistola->municion!=0){
        pistola->disparo(this->actualTexture.getPosition(),vista);
        pistola->municion--;
    }
}



Vector2f Personaje::getPosition(){
    return this->actualTexture.getPosition();
}

void Personaje::saltar(int &y){
    
    if(this->contSalto<150){
        y=-1;
        contSalto++;

    }else{
        this->salto=true;
        return;
    }

   

            
}


void Personaje::recargar(bool &recarga){
    if(this->pistola!=nullptr){
        if(contRecarga==500){
        this->pistola->municion=this->pistola->getMun();
        contRecarga=0;
        recarga=false;
    }
    contRecarga++;
    }
}