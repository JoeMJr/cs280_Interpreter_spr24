//
// Created by josep on 4/12/2024.
//

#include "val.h"
// By Joseph Middleton Jr.

// numeric overloaded add this to op
Value Value::operator+(const Value &op) const{
    Value Add;
    Add.SetType(this->GetType());
    int prodI = 0;
    double prodR = 0;
    // BOTH INTS
    if(Add.GetType() == VINT && op.GetType() == VINT){
        int myVal = this->GetInt();
        prodI = myVal + op.GetInt();
        return Value(prodI);
    }
        // BOTH REALS
    else if(Add.GetType() == VREAL && op.GetType() == VREAL){
        double myVal = this->GetReal();
        prodR = myVal + op.GetReal();
        return Value(prodR);
    }
        //
    else if(Add.GetType() == VINT && op.GetType() == VREAL){
        int myVal = this->GetInt();
        double temp = double(myVal);
        prodR = temp + op.GetReal();
        return Value(prodR);
    }
        //
    else if(Add.GetType() == VREAL && op.GetType() == VINT){
        double myVal = this->GetReal();
        double temp = double(op.GetInt());
        prodR = temp + myVal;
        return Value(prodR);
    }
    else{
        return Value();
    }
}

Value Value::operator-(const Value &op) const{
    Value Sub;
    Sub.SetType(this->GetType());
    int prodI = 0;
    double prodR = 0;
    // BOTH INTS
    if(Sub.GetType() == VINT && op.GetType() == VINT){
        int myVal = this->GetInt();
        prodI = myVal - op.GetInt();
        return Value(prodI);
    }
        // BOTH REALS
    else if(Sub.GetType() == VREAL && op.GetType() == VREAL){
        double myVal = this->GetReal();
        prodR = myVal - op.GetReal();
        return Value(prodR);
    }
        //
    else if(Sub.GetType() == VINT && op.GetType() == VREAL){
        int myVal = this->GetInt();
        double temp = double(myVal);
        prodR = temp - op.GetReal();
        return Value(prodR);
    }
        //
    else if(Sub.GetType() == VREAL && op.GetType() == VINT){
        double myVal = this->GetReal();
        double temp = double(op.GetInt());
        prodR = temp - myVal;
        return Value(prodR);
    }
    else{
        return Value();
    }
}

// numeric overloaded multiply this by op
Value Value::operator*(const Value &op) const{
    Value Mult;
    Mult.SetType(this->GetType());
    int prodI = 0;
    double prodR = 0;
    // BOTH INTS
    if(Mult.GetType() == VINT && op.GetType() == VINT){
        int myVal = this->GetInt();
        prodI = myVal * op.GetInt();
        return Value(prodI);
    }
    // BOTH REALS
    else if(Mult.GetType() == VREAL && op.GetType() == VREAL){
        double myVal = this->GetReal();
        prodR = myVal * op.GetReal();
        return Value(prodR);
    }
    //
    else if(Mult.GetType() == VINT && op.GetType() == VREAL){
        int myVal = this->GetInt();
        double temp = double(myVal);
        prodR = temp * op.GetReal();
        return Value(prodR);
    }
    //
    else if(Mult.GetType() == VREAL && op.GetType() == VINT){
        double myVal = this->GetReal();
        double temp = double(op.GetInt());
        prodR = temp * myVal;
        return Value(prodR);
    }
    else{
        return Value();
    }
}

Value Value::operator/(const Value &op) const{
    Value Div;
    Div.SetType(this->GetType());
    int prodI = 0;
    double prodR = 0;
    // BOTH INTS
    if(Div.GetType() == VINT && op.GetType() == VINT){
        int myVal = this->GetInt();
        prodI = myVal / op.GetInt();
        return Value(prodI);
    }
        // BOTH REALS
    else if(Div.GetType() == VREAL && op.GetType() == VREAL){
        double myVal = this->GetReal();
        if(op.GetReal() == 0){
            return Value();
        }
        prodR = myVal / op.GetReal();
        return Value(prodR);
    }
        //
    else if(Div.GetType() == VINT && op.GetType() == VREAL){
        int myVal = this->GetInt();
        double temp = double(myVal);
        prodR = temp / op.GetReal();
        return Value(prodR);
    }
        //
    else if(Div.GetType() == VREAL && op.GetType() == VINT){
        double myVal = this->GetReal();
        double temp = double(op.GetInt());
        prodR = temp / myVal;
        return Value(prodR);
    }
    else{
        return Value();
    }
}

//string concatenation of this with op
Value Value::Catenate(const Value &op) const {
    Value Cat;
    Cat.SetType(this->GetType());
    if(Cat.T == VSTRING && op.GetType() == VSTRING){
        string temp = "";
        string cats = this->GetString();
        temp.append(cats);
        temp.append(op.GetString());
        return Value(temp);
    }
    else{
        return Value();
    }
}

//compute the value of this raised to the exponent op
Value Value::Power(const Value &op) const {
    Value Powr;
    Powr.SetType(this->GetType());
    double prodD = 0;
    // BOTH INTS
    if(Powr.T == VINT && op.GetType() == VINT){
        int t = this->GetInt();
        prodD = pow(t, op.GetInt());
        return Value(prodD);
    }
        // BOTH REALS
    else if(Powr.T == VREAL && op.GetType() == VREAL){
        double t = this->GetReal();
        prodD = pow(t, op.GetReal());
        return Value(prodD);
    }
        //
    else if(Powr.T == VINT && op.GetType() == VREAL){
        int t = this->GetInt();
        double temp = double(t);
        prodD = pow(temp, op.GetReal());
        return Value(prodD);
    }
        //
    else if(Powr.T == VREAL && op.GetType() == VINT){
        double t = this->GetReal();
        double temp = op.GetInt();
        prodD = pow(t, temp);
        return Value(prodD);
    }
    else{
        return Value();
    }
}


//overloaded less than operator of this with op
Value Value::operator<(const Value &op) const {
    Value Compr;
    Compr.SetType(this->GetType());
    bool tf = false;
    // BOTH INTS
    if(Compr.T == VINT && op.GetType() == VINT){
        int myVal = this->GetInt();
        tf = myVal < op.GetInt();
        return Value(tf);
    }
        // BOTH REALS
    else if(Compr.T == VREAL && op.GetType() == VREAL){
        double myVal = this->GetReal();
        tf = myVal < op.GetReal();
        return Value(tf);
    }
        //
    else if(Compr.T == VINT && op.GetType() == VREAL){
        int myVal = this->GetInt();
        double temp = double(myVal);
        tf = temp < op.GetReal();
        return Value(tf);
    }
        //
    else if(Compr.T == VREAL && op.GetType() == VINT){
        double temp = double(op.GetInt());
        double myVal = this->GetReal();
        tf = myVal < temp;
        return Value(tf);
    }
    else{
        return Value();
    }
}

//overloaded less than operator of this with op
Value Value::operator>(const Value &op) const {
    Value Compr;
    Compr.SetType(this->GetType());
    bool tf = false;
    // BOTH INTS
    if(Compr.T == VINT && op.GetType() == VINT){
        int myVal = this->GetInt();
        tf = myVal > op.GetInt();
        return Value(tf);
    }
        // BOTH REALS
    else if(Compr.T == VREAL && op.GetType() == VREAL){
        double myVal = this->GetReal();
        tf = myVal > op.GetReal();
        return Value(tf);
    }
        //
    else if(Compr.T == VINT && op.GetType() == VREAL){
        int myVal = this->GetInt();
        double temp = double(myVal);
        tf = temp > op.GetReal();
        return Value(tf);
    }
        //
    else if(Compr.T == VREAL && op.GetType() == VINT){
        double temp = double(op.GetInt());
        double myVal = this->GetReal();
        tf = myVal > temp;
        return Value(tf);
    }
    else{
        return Value();
    }
}

//overloaded less than operator of this with op
Value Value::operator==(const Value &op) const {
    Value Compr;
    Compr.SetType(this->GetType());
    bool tf = false;
    // BOTH INTS
    if(Compr.T == VINT && op.GetType() == VINT){
        int myVal = this->GetInt();
        tf = myVal == op.GetInt();
        return Value(tf);
    }
        // BOTH REALS
    else if(Compr.T == VREAL && op.GetType() == VREAL){
        double myVal = this->GetReal();
        tf = myVal == op.GetReal();
        return Value(tf);
    }
        //
    else if(Compr.T == VINT && op.GetType() == VREAL){
        int myVal = this->GetInt();
        double temp = double(myVal);
        tf = temp == op.GetReal();
        return Value(tf);
    }
        //
    else if(Compr.T == VREAL && op.GetType() == VINT){
        double temp = double(op.GetInt());
        double myVal = this->GetReal();
        tf = myVal == temp;
        return Value(tf);
    }
    else{
        return Value();
    }
}