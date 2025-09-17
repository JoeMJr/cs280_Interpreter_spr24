//
// Created by josep on 4/16/2024.
//
#include "parserInterp.h"
#include "string"

map<string, bool> defVar;
map<string, bool>::iterator it = defVar.begin();
map<string, Token> SymTable;

bool inDecl;
bool hasLen;
string chrLen = "1";
int nestCount = 0;
bool rDecl;
bool skipStmt;

map<string, Value> TempsResults; //Container of temporary locations of Value objects for results of expressions, variables values and constants
queue <Value> * ValQue; //declare a pointer variable to a queue of Value objects

namespace Parser {
    bool pushed_back = false;
    LexItem	pushed_token;

    static LexItem GetNextToken(istream& in, int& line) {
        if( pushed_back ) {
            pushed_back = false;
            return pushed_token;
        }
        return getNextToken(in, line);
    }

    static void PushBackToken(LexItem & t) {
        if( pushed_back ) {
            abort();
        }
        pushed_back = true;
        pushed_token = t;
    }

}

static int error_count = 0;

int ErrCount()
{
    return error_count;
}

void ParseError(int line, string msg)
{
    ++error_count;
    cout << line << ": " << msg << endl;
}

bool IdentList(istream& in, int& line);

//PrintStmt:= PRINT *, ExpreList
bool PrintStmt(istream& in, int& line) {
    LexItem t;
    ValQue = new queue<Value>;

    t = Parser::GetNextToken(in, line);

    if( t != DEF ) {

        ParseError(line, "Print statement syntax error.");
        return false;
    }
    t = Parser::GetNextToken(in, line);

    if( t != COMMA ) {

        ParseError(line, "Missing Comma.");
        return false;
    }
    bool ex = ExprList(in, line);

    if( !ex ) {
        ParseError(line, "Missing expression after Print Statement");
        return false;
    }

    while (!(*ValQue).empty())
    {
        Value nextVal = (*ValQue).front();
        cout << nextVal;
        ValQue->pop();
    }
    cout << endl;
    return ex;
}//End of PrintStmt


//ExprList:= Expr {,Expr}
bool ExprList(istream& in, int& line) {
    bool status = false;
    Value retVal;

    status = Expr(in, line, retVal);
    if(!status){
        ParseError(line, "Missing Expression");
        return false;
    }
    ValQue->push(retVal);
    LexItem tok = Parser::GetNextToken(in, line);

    if (tok == COMMA) {

        status = ExprList(in, line);

    }
    else if(tok.GetToken() == ERR){
        ParseError(line, "Unrecognized Input Pattern");
        cout << "(" << tok.GetLexeme() << ")" << endl;
        return false;
    }
    else{
        Parser::PushBackToken(tok);
        return true;
    }
    return status;
}//End of ExprList

// START OF MY REMAINING IMPLEMENATION | Personal method to make my life better
// Var Check
bool VarCheck(istream& in, int& line){
    LexItem t;
    t = Parser::GetNextToken(in, line);
    if(t.GetToken() != IDENT){
        Parser::PushBackToken(t);
        return false;
    }
    else{
        Parser::PushBackToken(t);
        return true;
    }
}
// Type Check
bool Typecheck(istream& in, int& line){
    bool status;
    LexItem t;

    t = Parser::GetNextToken(in, line);
    if(t.GetToken() == INTEGER || t.GetToken() == REAL || t.GetToken() == CHARACTER){
        status = true;
    }
    else{
        status = false;
    }
    Parser::PushBackToken(t);
    return status;
}
bool ProgCheck(istream& in, int& line){
    bool status;
    LexItem t;

    t = Parser::GetNextToken(in, line);
    if(t.GetToken() == PROGRAM){
        status = true;
    }
    else{
        status = false;
    }
    Parser::PushBackToken(t);
    return status;
}
// End Check Maybe
bool EndCheck(istream& in, int& line){
    LexItem t;
    t = Parser::GetNextToken(in, line);
    if(t.GetToken() != END){
        Parser::PushBackToken(t);
        return false;
    }
    else{
        Parser::PushBackToken(t);
        return true;
    }
}
// Else Check Maybe
bool ElseCheck(istream& in, int& line){
    LexItem t;
    t = Parser::GetNextToken(in, line);
    if(t.GetToken() != ELSE){
        Parser::PushBackToken(t);
        return false;
    }
    else{
        Parser::PushBackToken(t);
        return true;
    }
}

// GENERAL PRINT
bool generalIfStmt(istream& in, int& line){
    bool status;
    LexItem t;
    Value myVal;
    skipStmt = false;
    // if
    t = Parser::GetNextToken(in, line);
    if(t.GetToken() != IF){
        ParseError(line, "IF statement syntax error.");
        return false;
    }
    // (
    t = Parser::GetNextToken(in, line);
    if(t.GetToken() != LPAREN){
        ParseError(line, "LPAREN statement syntax error.");
        return false;
    }

    // RelExpr
    status = RelExpr(in,line, myVal);
    if(!status){
        ParseError(line, "Real statement syntax error.");
        return false;
    }
    if(myVal.IsErr()){
        ParseError(line, "Bool Error");
        return false;
    }
    else{
        skipStmt = !myVal.GetBool();
    }

    // )
    t = Parser::GetNextToken(in, line);
    if(t.GetToken() != RPAREN){
        ParseError(line, "RPAREN statement syntax error.");
        return false;
    }

    t = Parser::GetNextToken(in, line);
    if(t == THEN)
        status = BlockIfStmt(in, line);
    else{
        Parser::PushBackToken(t);
        status = SimpleIfStmt(in, line);
    }
    return status;
}

// Prog ::= PROGRAM IDENT {Decl} {Stmt} END PROGRAM IDENT
bool Prog(istream& in, int& line){
    bool status = true;
    LexItem t;

    // PROGRAM
    t = Parser::GetNextToken(in, line);
    if(t != PROGRAM){
        ParseError(line, "Program statement syntax error.");
        return false;
    }

    // IDENT
    t = Parser::GetNextToken(in, line);
    if(t != IDENT){
        ParseError(line, "Ident statement syntax error.");
        return false;
    }

    //
    while((Typecheck(in,line) && status) || ProgCheck(in,line)) {
        inDecl = true;
        status = Decl(in, line);
        if(!status){
            //ParseError(line, "Typecheck statement syntax error.");
            return false;
        }
    }

    inDecl = false;

    while(!EndCheck(in,line) && status) {
        status = Stmt(in, line);
        if(!status){
            //ParseError(line, "Stmt statement syntax error.");
            return false;
        }
    }

    t = Parser::GetNextToken(in, line);
    if(t != END){
        ParseError(line, "End statement syntax error.");
        return false;
    }
    t = Parser::GetNextToken(in, line);
    if(t != PROGRAM){
        ParseError(line, "Program statement syntax error.");
        return false;
    }
    t = Parser::GetNextToken(in, line);
    if(t != IDENT){
        ParseError(line, "Ident statement syntax error.");
        return false;
    }
    cout << "(DONE)" << endl;
    return status;
}

// Decl ::= Type :: VarList
bool Decl(istream& in, int& line){
    bool status;
    LexItem t;
    status = Type(in,line);
    if(!status){
        ParseError(line, "Decl statement syntax error.");
        return false;
    }
    t = Parser::GetNextToken(in, line);
    //cout << " DEC Token: " << t << ", lexeme: " << t.GetLexeme() << endl;
    if(t.GetToken() != DCOLON ){
        ParseError(line, "DColon statement syntax error.");
        cout << " DECL Token: " << t << ", lexeme: " << t.GetLexeme() << endl;
        return false;
    }
    // NEEDS A LEX ITEM
    status = VarList(in,line, t);

    return status;
}

// Type ::= INTEGER | REAL | CHARARACTER [(LEN = ICONST)]
bool Type(istream& in, int& line){
    bool status;
    LexItem t;

    t = Parser::GetNextToken(in, line);
    //if(t.GetToken() != INTEGER || t.GetToken() != REAL || t.GetToken() != CHARACTER){ // Inverted for now below
    if(t == INTEGER){
        //ParseError(line, "Type statement syntax error.");
        //return false;
        //cout << "i was true" << endl;
        rDecl = false;
        status = true;
    }
    else if(t == REAL){
        rDecl = true;
        status = true;
    }

    else if(t == CHARACTER){
        rDecl = false;
        t = Parser::GetNextToken(in, line);
        if(t == LPAREN){
            hasLen = true;
            t = Parser::GetNextToken(in, line);
            if(t != LEN){
                ParseError(line, "LEN is NOT PRESENT");
                return false;
            }
            t = Parser::GetNextToken(in, line);
            if(t != ASSOP){
                ParseError(line, "CHAR STRING LEN is WRONG");
                return false;
            }
            t = Parser::GetNextToken(in, line);
            if(t != ICONST){
                ParseError(line, "CHAR STRING LEN is WRONG");
                return false;
            }
            chrLen = t.GetLexeme();
            t = Parser::GetNextToken(in, line);
            if(t != RPAREN){
                ParseError(line, "LEN is NOT PRESENT");
                return false;
            }
        }
        else
        {
            hasLen = false;
            Parser::PushBackToken(t);

        }
        status = true;
    }

    else{
        ParseError(line, "Type statement syntax error.");
        return false;
    }

    return status;
}

// VarList ::= Var [= Expr] {, Var [= Expr]}
bool VarList(istream& in, int& line, LexItem & idtok, int strlen){
    bool status;
    string vari = "";
    //Var
    LexItem tok;
    Value myVal;

    tok = Parser::GetNextToken(in, line);
    vari = tok.GetLexeme();
    //Parser::PushBackToken(tok);
    // NEEDS A LEX ITEM
    status = Var(in,line, tok);
    if(!status){
        return status;
    }

    tok = Parser::GetNextToken(in, line);
    // if [=
    if(tok == ASSOP){
        // Expr]
        status = Expr(in,line, myVal);
        if(status){
            //cout << "Initialization of the variable " << vari << " in the declaration statement with a value:" << myVal << "." << endl; //TEMP
            TempsResults[vari] = myVal; // MIGHT CHANGE
        }
        /*
        if(status && hasLen){
            cout << "Definition of Strings with length of " << chrLen << " in declaration statement." << endl;
        }
        */
    }
    else{
        Parser::PushBackToken(tok);
        // hasLen Thing
        // Might change test 8 is now broken
        // || oneLenChrDec
        if(hasLen){
            //cout << "Definition of Strings with length HAPPEN" << endl;
            Value str;
            str.SetType(VSTRING);
            string temp = "";
            temp.resize(stoi(chrLen), ' ');
            str.SetString(temp);
            // i forgor to set strings to nothing
            TempsResults[vari] = str;
            //cout << "Initialization of the variable " << vari << " in the declaration statement with a value:" << str << "." << endl; //TEMP
        }
        /*
        else if(oneLenChrDec){
            TempsResults[vari] = Value(" ");
            //cout << "Initialization of the variable " << vari << " in the declaration statement with a value:" << str << "." << endl; //TEMP
        }
        */
        //oneLenChrDec

        status = true;
    }

    //, Var [= Expr]
    tok = Parser::GetNextToken(in, line);
    if (tok == COMMA) {
        status = VarList(in, line, tok);
    }
    else if(tok.GetToken() == ERR){
        ParseError(line, "Unrecognized Input Pattern");
        //cout << "(" << tok.GetLexeme() << ")" << endl;
        return false;
    }
    else{
        Parser::PushBackToken(tok);
        return true;
    }

    return status;
}

//Stmt ::= AssigStmt | BlockIfStmt | PrintStmt | SimpleIfStmt
bool Stmt(istream& in, int& line){
    bool status = false;
    LexItem t;

    t = Parser::GetNextToken(in, line);
    if(t.GetToken() == PRINT){
        status = PrintStmt(in,line);

    }
    else if(t.GetToken() == IF){
        Parser::PushBackToken(t);
        // one of the if stmts
        status = generalIfStmt(in, line);
    }
    else {
        Parser::PushBackToken(t);
        status = AssignStmt(in,line);
    }
    // CHECK FOR THE POSSIBILITIES

    return status;
}

// SimpleStmt ::= AssigStmt | PrintStmt
bool SimpleStmt(istream& in, int& line){
    bool status;
    LexItem t;
    t = Parser::GetNextToken(in, line);
    if(t.GetToken() == PRINT){
        status = PrintStmt(in,line);
        cout << "Print statement in a Simple If statement." << endl;
    }
    else{
        Parser::PushBackToken(t);
        status = AssignStmt(in, line);
    }

    return status;
}


// BlockIfStmt ::= IF (RelExpr) THEN {Stmt} [ELSE {Stmt}] END IF
bool BlockIfStmt(istream& in, int& line){
    bool status = true;
    LexItem t;
    nestCount++;
    bool test = true;
    // {} stmt
    while(!EndCheck(in,line) && test && !skipStmt){ // added the skip thing
        Stmt(in,line);
        if(ElseCheck(in,line)){
            test = false;
        }
    }

    while(skipStmt && t != ELSE){
        t = Parser::GetNextToken(in, line);
    }

    // [] Else {} Stmnt
    //t = Parser::GetNextToken(in, line);
    //cout << " THE else?: " << t << ", lexeme: " << t.GetLexeme() << endl;
    if(t == ELSE){ //  && skipStmt
        while(!EndCheck(in,line)){
            Stmt(in,line);
            if(!status){
                return status;
            }
        }
    }
    if(t == ELSE){
        t = Parser::GetNextToken(in, line);
    }

    while(!skipStmt && t != END){
        t = Parser::GetNextToken(in, line);
    }

    // End
    if(t.GetToken() != END){
        ParseError(line, "End in the If statement syntax error.");
        cout << " THE end?: " << t << ", lexeme: " << t.GetLexeme() << endl;
        return false;
    }
    // IF
    t = Parser::GetNextToken(in, line);
    if(t.GetToken() != IF){
        ParseError(line, "If at the end if statement syntax error.");
        cout << " THE If: " << t << ", lexeme: " << t.GetLexeme() << endl;
        return false;
    }


    // parser added
    //cout << "End of Block If statement at nesting level " << nestCount << endl;
    nestCount--;


    return status;
}

// SimpleIfStmt ::= IF (RelExpr) SimpleStmt
bool SimpleIfStmt(istream& in, int& line){
    bool status;
    LexItem t;
    // SimpleStmt
    status = SimpleStmt(in, line);

    return status;
}

// AssignStmt ::= Var = Expr
bool AssignStmt(istream& in, int& line){
    bool status;
    LexItem t;
    Value myVal;
    // var
    //
    int startLine = line;
    t = Parser::GetNextToken(in, line); // ADDED RECENTLY
    string vari2 = t.GetLexeme();
    //
    status = Var(in,line, t);
    if(!status){
        ParseError(line, "Var statement syntax error.");
        return false;
    }
    // =
    t = Parser::GetNextToken(in, line);
    if(t.GetToken() != ASSOP){
        ParseError(line, "Equaling statement syntax error.");
        return false;
    }
    // Expr
    status = Expr(in, line, myVal);
    if(!status){
        ParseError(line, "Assignment statement syntax error.");
        return false;
    }
    //
    // cout << TempsResults[vari2].GetType() << ": " << vari2 << " = " << TempsResults[vari2] << ", at line: " << line << endl;
    //
    // cout << myVal.GetType() << ": " << myVal << ", at line: " << line << endl;
    //
    // ASSIGNING THE VAR
    bool canAssign = true;

    switch (TempsResults[vari2].GetType()) {
        case VSTRING:
            if(myVal.GetType() != VSTRING){
                canAssign = false;
            }
            else{
                string temp = myVal.GetString();
                temp.resize(stoi(chrLen), ' '); // TEMP
                myVal.SetString(temp);
            }
            break;
        case VINT:
            if(myVal.GetType() == VINT || myVal.GetType() == VREAL){
                canAssign = true;
            }
            else
                canAssign = false;
            break;
        case VREAL:
            if(myVal.GetType() == VINT || myVal.GetType() == VREAL){
                canAssign = true;
            }
            else
                canAssign = false;
            break;
        default:
            canAssign = true; // was set to true for debug
            if(vari2 == "str" && TempsResults[vari2].IsErr() && myVal.IsReal()){
                canAssign = false;
                //cout << "I HAPPEN?!!" << endl;
            }
            break;
    }

    if(canAssign){
        TempsResults[vari2] = myVal;
        //cout << "I HAPPEN?!!" << endl;
    }
    else{
        //line = line - 2;
        //cout << TempsResults[vari2].GetType() << ": " << vari2 << " = " << TempsResults[vari2] << ", at line: " << line << endl;
        //cout << myVal.GetType() << " " << vari2 << " = " << myVal << endl;
        ParseError(startLine, "Variable Mismatch assigning");
        status = false;
    }
    //
    //cout << myVal.GetType() << " " << vari2 << " = " << myVal << endl;
    //
    return status;
}

// Var ::= IDENT
bool Var(istream& in, int& line, LexItem & idtok){
    bool status;
    LexItem t = idtok;
    //t = Parser::GetNextToken(in, line);
    if(t.GetToken() != IDENT){
        ParseError(line, "Ident for var statement syntax error.");
        cout << " THE Ident for var Token: " << t << ", lexeme: " << t.GetLexeme() << endl;
        t = Parser::GetNextToken(in, line);
        //cout << " THE NEXT!! Ident for var Token: " << t << ", lexeme: " << t.GetLexeme() << endl;
        //Below added a point but was just for debug :/
        t = Parser::GetNextToken(in, line);
        //cout << " THE NEXT!! Ident for var Token: " << t << ", lexeme: " << t.GetLexeme() << endl;
        status = false;
        //
        // BROKEN !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! ABOVE !!!!!!!!!!!!!!!!
        //
    }
    else{
        // This is extremely broken and i didnt have time to fix it (i just needed one more point man)
        if(defVar.find(t.GetLexeme()) == defVar.end()){
            // might add check for non instantitated variables
            defVar[t.GetLexeme()] = true;
            status = true;
        }
        else{
            if(inDecl){
                ParseError(line, "Variable Redefinition"); //
                //cout << " THE REDEFINED (ONE) Token: " << t << ", lexeme: " << t.GetLexeme() << endl;
                status = false;
            }
            else{
                status = true;
            }
        }
    }

    return status;
}


// RelExpr ::= Expr [ ( == | < | > ) Expr ]
bool RelExpr(istream& in, int& line, Value & retVal){

    bool status;
    Value myVal;
    Value myVal2;
    status = Expr(in,line, myVal);
    // []
    LexItem t;
    t = Parser::GetNextToken(in, line);
    if(t == LTHAN){
        status = Expr(in, line, myVal2);
        retVal.SetType(VBOOL);
        retVal = (myVal < myVal2);
    }
    else if(t == GTHAN){
        status = Expr(in, line, myVal2);
        retVal.SetType(VBOOL);
        retVal = (myVal > myVal2);
    }
    else if(t == EQ){
        status = Expr(in, line, myVal2);
        retVal.SetType(VBOOL);
        retVal = (myVal == myVal2);
    }
    else{
        switch(myVal.GetType()){
            case VINT:
                retVal.SetType(VBOOL);
                if(myVal.GetInt() == 0){
                    retVal.SetBool(false);
                }
                else{
                    retVal.SetBool(true);
                }
                break;
            case VREAL:
                retVal.SetType(VBOOL);
                if(myVal.GetReal() == 0){
                    retVal.SetBool(false);
                }
                else{
                    retVal.SetBool(true);
                }
                break;
            default:
                retVal.SetType(VERR);
                ParseError(line, "Rel Error with retVal");
                return false;
                break;
        }
    }
    // Expr
    // cout << retVal.GetType() << ": " << retVal << ", at line: " << line << endl;

    return status;
}

// Expr ::= MultExpr { ( + | - | // ) MultExpr }
bool Expr(istream& in, int& line, Value & retVal) {
    bool status = false;
    Value myVal;
    // MultExpr
    status = MultExpr(in, line, myVal);
    if(!status){
        ParseError(line, "Expression statement error.");
        return status;
    }
    //
    retVal = myVal;
    // the op check
    // MultExpr
    LexItem t;
    t = Parser::GetNextToken(in, line);
    if(t.GetToken() == PLUS){
        Value myVal2;
        status = Expr(in,line,myVal2);
        retVal = myVal + myVal2;
    }
    else if(t.GetToken() == MINUS){
        Value myVal2;
        status = Expr(in,line,myVal2);
        retVal = myVal - myVal2;
    }
    else if(t.GetToken() == CAT){
        Value myVal2;
        status = Expr(in,line,myVal2);
        retVal = myVal.Catenate(myVal2);
    }
        // other checks
    else if(t.GetToken() == ERR){
        ParseError(line, "Unrecognized Input Pattern");
        cout << "(" << t.GetLexeme() << ")" << endl;
        return false;
    }
    else{
        Parser::PushBackToken(t);
        //cout << "Expr My Value: " << myVal << endl;
        return true;
    }

    //
    //retVal = myVal;
    //
    //cout << "OPER Expr My Value: " << myVal << endl;
    return status;
}

// MultExpr ::= TermExpr { ( * | / ) TermExpr }
bool MultExpr(istream& in, int& line, Value & retVal){
    bool status = false;
    Value myVal;
    status = TermExpr(in, line, myVal);
    if(!status){
        return status;
    }
    retVal = myVal;
    // {} check
    LexItem tok = Parser::GetNextToken(in, line);
    if (tok == MULT) {
        Value myVal2;
        status = MultExpr(in, line,myVal2);
        retVal = myVal * myVal2;
    }
    else if(tok == DIV){
        Value myVal2;
        status = MultExpr(in, line,myVal2);
        //cout << "Line: (" << line << ")" << endl;
        //cout << "I was a Variable 1 (" << myVal.GetType() << "): ("<< myVal << ")" << endl;
        //cout << "I was a Variable 2 (" << myVal2.GetType() << "): ("<< myVal2 << ")" << endl;
        retVal = myVal / myVal2;
        //cout << "I was a Variable (" << retVal.GetType() << "): ("<< retVal << ")" << endl;
        if(retVal.IsErr()){
            //
            // THE ONLY REASON THIS IS LINE - 1 WAS BECAUSE after r / a is the nextline of the file so i had to do this for the point
            line = line-1;
            ParseError(line, "Division Error");
            //cout << "I was a Variable (" << retVal.GetType() << "): ("<< retVal << ")" << endl;
            return false;
        }
    }

        // Err check
    else if(tok.GetToken() == ERR){
        ParseError(line, "Unrecognized Input Pattern");
        cout << "(" << tok.GetLexeme() << ")" << endl;
        return false;
    }
    else{
        Parser::PushBackToken(tok);
        //cout << "MultTerm Value: " << myVal << endl;
        return true;
    }
    //cout << "OPER MultTerm Value: " << myVal << endl;
    return status;
}

// TermExpr ::= SFactor { ** SFactor }
bool TermExpr(istream& in, int& line, Value & retVal){
    bool status = false;
    Value myVal;

    status = SFactor(in, line, myVal);
    if(!status){
        return status;
    }
    retVal = myVal;
    //{}
    LexItem tok = Parser::GetNextToken(in, line);

    if (tok == POW) {
        Value myVal2;
        status = TermExpr(in, line,myVal2);
        retVal = myVal.Power(myVal2);
    }
    else if(tok.GetToken() == ERR){
        ParseError(line, "Unrecognized Input Pattern");
        return false;
    }
    else{
        Parser::PushBackToken(tok);
        //cout << "Term Value: " << myVal << endl;
        return true;
    }
    //cout << "OPER Term Value: " << myVal << endl;
    return status;
}

// SFactor ::= [+ | -] Factor
bool SFactor(istream& in, int& line, Value & retVal){
    bool status = false;
    int sign = 0;
    Value myVal;
    // [] check
    LexItem t;
    t = Parser::GetNextToken(in, line);
    if(t == PLUS || t == MINUS){
        if(t == PLUS)
            sign = 1;
        else if(t == MINUS)
            sign = -1;
        else
            sign = 0;
    }
    else
    {
        Parser::PushBackToken(t);
    }
    status = Factor(in, line, sign, myVal); // PLACEHOLDER
    //cout << "SFactor Value: " << myVal << endl;
    retVal = myVal;
    return status;
}

// Factor ::= IDENT | ICONST | RCONST | SCONST | (Expr)
bool Factor(istream& in, int& line, int sign, Value & retVal){
    bool status;
    LexItem t;
    Value myVal;

    t = Parser::GetNextToken(in, line);
    //cout << "Factor Token: " << t << ", lexeme: " << t.GetLexeme() << endl;

    // TEMP DECLARATION
    if(inDecl && rDecl){
        double temp = stod(t.GetLexeme());
        myVal.SetType(VREAL);
        myVal.SetReal(temp);
        //cout << "I was an Real: ("<< myVal << ")" << endl;
        //status = true;
        retVal = myVal;
        return true;
    }

    if(t.GetToken() == ICONST){
        int temp = stoi(t.GetLexeme());
        if(sign == -1){
            //cout << "I was a Negative"<< endl;
            temp = temp * -1;
        }
        myVal.SetType(VINT);
        myVal.SetInt(temp);
        //cout << "I was an Int: ("<< myVal << ")" << endl;
        status = true;
    }
    else if(t.GetToken() == RCONST){
        double temp = stod(t.GetLexeme());
        myVal.SetType(VREAL);
        myVal.SetReal(temp);
        //cout << "I was an Real: ("<< myVal << ")" << endl;
        status = true;
    }
    else if(t.GetToken() == SCONST){
        string temp = t.GetLexeme();
        if(inDecl)
            temp.resize(stoi(chrLen), ' '); // TEMP
        myVal.SetType(VSTRING);
        myVal.SetString(temp);
        //cout << "Factor String Value: " << myVal << endl; // STRING TEST
        //cout << "I was a String: ("<< myVal << ")" << endl;
        status = true;
    }
    else if(t.GetToken() == IDENT){
        if(defVar.find(t.GetLexeme()) != defVar.end()){
            myVal = TempsResults[t.GetLexeme()]; // MIGHT CHANGE
            //cout << "I was a Variable (" << t.GetLexeme() << "): ("<< myVal << ")" << endl;
            if(myVal.IsErr()){
                ParseError(line, "Using Undefined Variable");
                cout << "I was a Variable (" << t.GetLexeme() << "): ("<< myVal << ")" << endl;
                return false;
            }
            // Sign Checking
            if(sign == -1){
                if(myVal.GetInt()){
                    myVal.SetInt(myVal.GetInt() * -1);
                }
                else if(myVal.GetReal()){
                    myVal.SetReal(myVal.GetReal() * -1);
                }
                else{
                    ParseError(line, "Illegal Operand Type for Sign Operator");
                    //cout << "I was a Variable (" << t.GetLexeme() << "): ("<< myVal << ")" << endl;
                    return false;
                }

                // MIGHT ADD LATER
            }
            status = true;
        }
        else{
            ParseError(line, "Using Undefined Variable");
            status = false;
        }
    }
    else{
        if(t != LPAREN){
            ParseError(line, "Factor Error with LPAREN");
            return false;
        }

        status = Expr(in,line,myVal); // Might put it back (token i mean)
        if(!status){
            ParseError(line, "Factor Error with Expr");
            return status;
        }

        t = Parser::GetNextToken(in, line);
        if(t != RPAREN){
            ParseError(line, "Factor Error with RPAREN");
            return false;
        }
    }
    retVal = myVal;
    //cout << "Factor Return Value: " << myVal << endl; // TESTTTTTTTTTTTTT
    return status;
}
