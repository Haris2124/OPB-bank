#include <iostream>

using namespace std;

class Publication
{
protected:
  string title;
  float price;

public:
  void getdata()
  {
    cout << "Enter title: ";
    getline(cin, title);
    cout << "Enter price: ";
    cin >> price;
    cin.ignore();
  }

  void putdata() const
  {
    cout << "Title: " << title << endl;
    cout << "Price: $" << price << endl;
  }
};

class Book : public Publication
{
private:
  int pageCount;

public:
  void getdata()
  {
    Publication::getdata();
    cout << "Enter number of pages: ";
    cin >> pageCount;
    cin.ignore();
  }

  void putdata() const
  {
    Publication::putdata();

    cout << "Page count: " << pageCount << endl;
  }
};

class Tape : public Publication
{
private:
  float playingTime;

public:
  void getdata()
  {
    Publication::getdata();
    cout << "Enter playing time (minutes): ";
    cin >> playingTime;
  }

  void putdata() const
  {
    Publication::putdata();
    cout << "Playing time: " << playingTime << " minutes" << endl;
  }
};

int main()
{
  Book b;
  Tape t;

  cout << "Enter details for the book:\n";
  b.getdata();

  cout << "\nEnter details for the tape:\n";
  t.getdata();

  cout << "\nBook details:\n";
  b.putdata();

  cout << "\nTape details:\n";
  t.putdata();

  return 0;
}
