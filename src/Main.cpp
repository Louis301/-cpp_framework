#include <iostream>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <string>
#include <vector>
#include <ctype.h>
#include <map>
#include <algorithm>

#include "wcarriage.hpp"


using namespace std;

enum EKeys
{
  EK_ESC = 27,
  EK_UP = 72,
  EK_DOWN = 80,
  EK_LEFT = 75,
  EK_RIGHT = 77,
  EK_Enter = 13,
  EK_SPACE = 32,
  EK_TAB = 9,
  EK_Backspace = 8,
  EK_None = -1,
  EK_Print = -2,
  EK_Delete = 83,
  EK_Arrows = -3
  // EK_End
  // EK_Home
};

enum EProgramState
{
  EPS_Ok,
  EPS_Exit
};


/*
EProgramState State_Program = EPS_Ok;
int x = 0, y = 0;
string text = "";
int max_lenght = 20;
int text_pos = 0;
bool text_changed = false;
int tb_width = 20;
EKeys change_mode = EK_None;
vector<EKeys> isprint_table = { EK_ESC, EK_Delete, EK_Backspace, EK_Print, EK_Arrows };
*/

EProgramState State_Program = EPS_Ok;
vector<EKeys> isprint_table = { EK_ESC, EK_Delete, EK_Backspace, EK_Print, EK_Arrows };


//------------------------------------------------------------------
static void clearkeys()
{
  while (_kbhit())
    _getch();
}

//------------------------------------------------------------------
static EKeys isprint_print(vector<EKeys>& cmd_table, string& par_symbol, EKeys &arrow_key)
{
  int ch = _getch();
  if (ch == 0 || ch == 0xe0)
    ch = _getch();

  auto result = std::find(begin(cmd_table), end(cmd_table), EKeys(ch));
    
  if ((EKeys)ch == EK_DOWN || (EKeys)ch == EK_UP || (EKeys)ch == EK_LEFT || (EKeys)ch == EK_RIGHT)
  {
    arrow_key = (EKeys)ch;
    return EK_Arrows;
  }
  
  if (isdigit(char(ch)) || char(ch) == '.')
  {
    par_symbol = char(ch);
    return EK_Print;
  }
  else
    par_symbol = "";

  if (result != end(cmd_table))
    return EKeys(ch);

  return EK_None;
}




//******************************************************************
class ATextBox
{
public:
  

  int Id = 0, X = 0, Y = 0;
  string Text = "";
  int Width = 20;
  EKeys Change_Mode = EK_None;
  EColor Text_Color, BG_Color;
  
  int text_max_lenght = 20;   // another class?
  int text_pos = 0;
  bool text_changed = false;
  
  
  //----------------------------
  ATextBox(int, int, EColor, EColor); //noexcept : Id(reinterpret_cast<size_t>(this)) {}
  void text_pos_change();   // another class?
  void Fill();
  void Change(bool _clear, string _char);
  void Show();
  void On_Click_Arrows(EKeys cmd);
  void Key_Handler();
};



//---------------------------------------------------------
ATextBox::ATextBox(int _x = 0, int _y = 0, EColor _text_color = EC_White, EColor _bg_color = EC_Black) //noexcept : Id(reinterpret_cast<size_t>(this))
{
  X = _x;
  Y = _y;
  Text_Color = _text_color;
  BG_Color = _bg_color;
}


//---------------------------------------------------------
void ATextBox::text_pos_change()
{
  switch (Change_Mode)
  {
    case EK_None:
      return;

    case EK_Delete:  
      text_pos = 0;  
      break;
    
    case EK_Backspace:
      if (text_pos > 0)
        text_pos--;
      break;

    case EK_Print:
      if (text_pos < Text.size() && text_pos < text_max_lenght && text_pos < Width)
        text_pos++;
      break;       
  }
}


//---------------------------------------------------------
void ATextBox::Fill()
{
  if (Change_Mode == EK_None)  // no change
    return;
  AsCarriage::Hide();

  if (Change_Mode == EK_Delete)
  { 
    text_pos_change();
    AsCarriage::Set_Coord(X + 1 + text_pos, Y);
    for (int i = text_pos; i < Width; i++)
      cout << " ";    
  }
  else if (Change_Mode == EK_Backspace)
  { 
    text_pos_change();
    AsCarriage::Set_Coord(X + 1 + text_pos, Y);
    for (int i = text_pos; i < Text.size(); i++)
      cout << Text[i];
    cout << " ";    
  }
  else if (Change_Mode == EK_Print)
  {    
    AsCarriage::Set_Coord(X + 1 + text_pos, Y);
    for (int i = text_pos; i < Text.size(); i++)    
       cout << Text[i];          
    text_pos_change();
  }

  AsCarriage::Set_Coord(X + 1 + text_pos, Y);
  AsCarriage::Hide(false);
}


//------------------------------------------------------------------
void ATextBox::Change(bool _clear = false, string _char = "")
{
  Change_Mode = EK_None;

  if (_clear)
  {
    Text = "";
    Change_Mode = EK_Delete;
  }
    
  if (_char == "")
  { 
    if (!Text.empty() && text_pos > 0)
    {
      Text.replace(text_pos - 1, 1, "");
      Change_Mode = EK_Backspace;
    }
      
  }
  else
  {    
    if (Text.size() < text_max_lenght && Text.size() < Width)
    {
      Text.insert(text_pos, _char);
      Change_Mode = EK_Print;
    }      
  }  
}


//------------------------------------------------------------------
void ATextBox::Show()
{
  AsCarriage::Set_Coord(X, Y);
  cout << "[ "; 
  AsCarriage::Set_Coord(X + Width, Y);
  cout << " ]";
  AsCarriage::Set_Coord(X + 1, Y);
}


//------------------------------------------------------------------
void ATextBox::On_Click_Arrows(EKeys cmd)
{
  int dx = 0;
  
  switch (cmd)
  {    
    case EK_LEFT:   
      if (text_pos > 0)
        dx = 1;   
      break;

    case EK_RIGHT:  
      if (text_pos < Text.size())      
        dx = -1;  
      break;
  }

  if (dx != 0)
    text_pos = text_pos - 1 * dx;

  AsCarriage::Set_Coord(X + 1 + text_pos, Y);
  Change_Mode = EK_None;
}

//------------------------------------------------------------------
void ATextBox::Key_Handler()
{
  string _symbol;
  EKeys cmd;
  EKeys arrow_key;

  do {
    cmd = isprint_print(isprint_table, _symbol, arrow_key);

    // ---------------------------------- init text
    switch (cmd)
    {
    case EK_Delete:
      Change(true);
      break;

    case EK_Backspace:
      Change();
      break;

    case EK_Print:
      Change(NULL, _symbol);
      break;

    case EK_ESC:
      State_Program = EPS_Exit;
      break;

    case EK_Arrows:
      On_Click_Arrows(arrow_key);
      break;

    case EK_None:
      break;
    };

    // ---------------------------------- print text
    Fill();

  } while (State_Program == EPS_Ok);
}





//==================================================================
int main(int argc, char** argv)
{  

  //show_textbox();  
  //key_handler();

  // how print a bolt text?
  
  
  ATextBox tb1 = ATextBox(2, 3, EC_Green, EC_Black);   // create
  tb1.Show();
  tb1.Key_Handler();


  ATextBox tb2 = ATextBox(0, 0, EC_Green, EC_Black);   // create
  tb2.Show();
  tb2.Key_Handler();



  printf("\n-- end program --");
 
  return EXIT_SUCCESS;
}

