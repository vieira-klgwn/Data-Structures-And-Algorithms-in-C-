#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Box.H>
#include <iostream>
#include <string>
#include <cstdlib>
#include <cctype>

using namespace std;


bool isValidInput(const string& str) {
    for (char c : str) {
        if (!isdigit(c) && c != '.') {
            return false;
        }
    }
    return true;
}

void calculate(Fl_Widget *w, void *data) {
    Fl_Input **inputs = (Fl_Input**)data;  
    string op = ((Fl_Button*)w)->label();  
    string input1_value = inputs[0]->value();
    string input2_value = inputs[1]->value();
    
   
    if (!isValidInput(input1_value) || !isValidInput(input2_value)) {
        inputs[2]->value("Error: Invalid input");  
        return;
    }

   
    double num1 = atof(input1_value.c_str());
    double num2 = atof(input2_value.c_str());
    double result = 0.0;

    
    if (op == "+") result = num1 + num2;
    else if (op == "-") result = num1 - num2;
    else if (op == "*") result = num1 * num2;
    else if (op == "/") {
        if (num2 == 0) {
            inputs[2]->value("Error: Division by zero"); 
            return;
        }
        result = num1 / num2;
    }

    
    char result_str[50];
    snprintf(result_str, sizeof(result_str), "%f", result);
    inputs[2]->value(result_str);  
}

int main(int argc, char **argv) {
    Fl_Window *window = new Fl_Window(400, 200, "Simple FLTK Calculator");

  
    Fl_Input *input1 = new Fl_Input(50, 20, 100, 30, "Num 1:");
    Fl_Input *input2 = new Fl_Input(50, 60, 100, 30, "Num 2:");
    Fl_Input *output = new Fl_Input(50, 100, 100, 30, "Result:");

    output->readonly(1);  

    
    Fl_Button *btn_add = new Fl_Button(200, 20, 40, 30, "+");
    Fl_Button *btn_sub = new Fl_Button(250, 20, 40, 30, "-");
    Fl_Button *btn_mul = new Fl_Button(200, 60, 40, 30, "*");
    Fl_Button *btn_div = new Fl_Button(250, 60, 40, 30, "/");

   
    Fl_Input *inputs[] = {input1, input2, output};

    
    btn_add->callback(calculate, inputs);
    btn_sub->callback(calculate, inputs);
    btn_mul->callback(calculate, inputs);
    btn_div->callback(calculate, inputs);

    window->end();
    window->show(argc, argv);

    return Fl::run();
}
