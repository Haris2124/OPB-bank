import java.util.Scanner;
import java.util.ArrayList;


class Book{
    boolean isborrowed = false;
     String BookName;
     String AuthorName;
     String ISBN;
static int totalbooks;

static{
    totalbooks = 0;
}
Book(String ISBN){
    this.BookName = "Unknown";
    this.AuthorName = "Unknown";
    this.ISBN = ISBN;
}
Book(String BookName,String AuthorName,String ISBN){
    this.BookName = BookName;
    this.AuthorName = AuthorName;
    this.ISBN = ISBN;
}

{
    totalbooks++;
}

void Isborrowed(){
    if(this.isborrowed){
       System.out.println("Book is already borrowed");
    }else{
        isborrowed = true;
        System.out.println("Enjoy Your Book! ");
    }
}

void returnbook(){
    if(this.isborrowed){
        System.out.println("Thank you for returning this book");
        isborrowed = false;
    }else{
        System.out.println("Book was not borrowed");
    }
}




}



public class code{
    public void AddBook(ArrayList<Book> BookCount){
               Scanner sc = new Scanner(System.in);
               System.out.print("Please Enter Books Name: ");
               String Name = sc.nextLine();
               System.out.print("Please Enter Authors Name: ");
               String Author = sc.nextLine();
               System.out.print("Please Enter Books ISBN: ");
               String ISBN = sc.nextLine();
               Book newBook = new Book(Name , Author , ISBN);
               BookCount.add(newBook);
               

    }

    public void RemoveBook(ArrayList<Book> BookCount){
        boolean isfound = false;
        Scanner sc = new Scanner(System.in);
        System.out.print("Please Enter book name");
        String Name = sc.nextLine();
        for(int i = 0 ; i < BookCount.size() ; i++){
          if(BookCount.get(i).BookName.equals(Name)){
            BookCount.remove(i);
            System.out.println("Book Removed Successfully");
            isfound = true;
            break;
          }
        }
     if(!isfound){
        System.out.println("Book not found");
     }



    
    }

    public void BorrowBook(ArrayList<Book> BookCount){
        Scanner sc = new Scanner(System.in); 
        System.out.print("Please Enter the book name: ");
        String Name = sc.nextLine();
        boolean isfound = false;

        for(int i = 0 ; i < BookCount.size() ; i++){
            if(BookCount.get(i).BookName.equals(Name)){
                BookCount.get(i).Isborrowed();
                isfound = true;
                break;
            }
        }

        if(!isfound){
            System.out.println("Book not found");
        }

        
    }

    public void ReturnBook(ArrayList<Book> BookCount){
        Scanner sc = new Scanner(System.in); 
        System.out.print("Please Enter the book name: ");
        String Name = sc.nextLine();
        boolean isfound = false;

        for(int i = 0 ; i < BookCount.size() ; i++){
            if(BookCount.get(i).BookName.equals(Name)){
                BookCount.get(i).returnbook();
                isfound = true;
                break;
            }
        }

        if(!isfound){
            System.out.println("Book not found");
        }

    }
    
    public void FindBook(ArrayList<Book> BookCount){
        Scanner sc = new Scanner(System.in); 
        System.out.print("Please Enter the book name: ");
        String Name = sc.nextLine();
        boolean isfound = false;

        for(int i = 0 ; i < BookCount.size() ; i++){
            if(BookCount.get(i).BookName.equals(Name)){
                System.out.println("Books name is:" + BookCount.get(i).BookName);
                System.out.println("Books Author is: " + BookCount.get(i).AuthorName);
                System.out.println("Books ISBN is: " + BookCount.get(i).ISBN);
                isfound = true;
                break;
            }
        }

        if(!isfound){
            System.out.println("Book not found");
        }
    }
    
    public static void main(String[] args){
        Scanner sc = new Scanner(System.in);
        ArrayList<Book> BookCount = new ArrayList<>();
        while(true) {
            
        System.out.println("---What would you like to do---");
        System.out.println("1. Add Book");
        System.out.println("2. Remove Book");
        System.out.println("3. Borrow Book");
        System.out.println("4. Return Book");
        System.out.println("5. Find Book");
        System.out.print("Choice: ");
        
        int choice = sc.nextInt();
        code obj = new code();
        switch (choice) {
            case 1:
                obj.AddBook(BookCount);
                break;
            case 2:
                obj.RemoveBook(BookCount);
            break;
            case 3:
                obj.BorrowBook(BookCount);
            break;
            case 4:
                obj.ReturnBook(BookCount);
            break;
            case 5:
               obj.FindBook(BookCount);
            break;
            default:
            System.out.println("Invalid Choice");
            break;
        }
        if(choice > 5){
            break;
        }
    }
sc.close();
}

}