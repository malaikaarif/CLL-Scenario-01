// Question 3: You are developing a photo slideshow feature for a gallery app where photos continuously
//  cycle in a loop. Users can add photos, delete unwanted ones, and view photos in a circular manner.
// •	Implement a Circular Linked List where each node stores a photo's ID and description.
// •	Write functions to:

// o	Add a photo at the end (addPhoto).
// o	Remove a photo by ID (removePhotoById).
// o	Search for a photo by ID (searchPhotoById).
// o	Print the slideshow photos for a specified number of cycles (printSlideshow(int cycles)).




#include <iostream>
#include <string>
using namespace std;
class Node{
    public:
      int id;
      string description;
      Node*next;

      Node(int id, string description){
        this -> id = id;
        this -> description = description;
        this -> next = NULL;
      }

      ~Node(){
        cout<<"Memory for node with id: "<<id << "and description "<<description<<endl;
        next=NULL;
      }

};


class Gallery{
    private:
    Node*head;
    Node*tail;
    public:
     Gallery(){
        head=NULL;
        tail=NULL;
     }

     void addPhotoAtEnd(int id, string description){
        Node*temp=new Node(id,description);
        if(head==NULL){
            head=temp;
            tail=temp;
            tail -> next = head;
            return;
        }

        tail -> next = temp;
        temp -> next = head;
        tail = temp;

     }


     void removePhotoById(int id){
        // if empty
        if(head==NULL){
            cout<<"Photo not present "<< endl;
            return;
        }

        // if At position 1
        Node*temp=head;
        if(head->id==id){
            head=head->next;
            tail->next=head;
            cout<< "Photo of id " << id << " having description "<< temp->description <<" deleted successfully!"<<endl;

     
            temp->next=NULL;
            delete temp;
            cout<<"Photo deleted successfully!"<<endl;
            return;
        }

        // Traversing
        Node*prev=head;
        Node*curr=head->next;
       
        while(curr != head && curr->id != id ){
            prev=curr;
            curr=curr-> next;
        }

        // middle node
        prev->next=curr->next;
        if(curr==tail){
            tail=prev;
        }

        cout<< "Photo of id " << id << " having description "<<curr->description <<"deleted successfully!"<<endl;

     
        curr->next=NULL;
        delete curr;

        

     }



     string searchPhotoById(int id){
        if(head==NULL){
            return "Empty";
        }
      Node*temp=head;
      do{
        if(temp->id == id){
            return temp->description;
        }
        temp=temp->next;
      }
      while(temp!=head);
      return "Not Found";
     }


     void print(int cycles){
        Node*temp=head;
        while(cycles--){
        do{
            cout<<temp->id<<"-";
            cout<<temp->description<<endl;
            temp=temp->next;
        }
        while(temp!=head);
        cout<<"--- cycle completed ---"<<endl;
    }
     }
};

int main(){
    Gallery gal;
    gal.addPhotoAtEnd(1,"A");
    gal.addPhotoAtEnd(2,"B");
    gal.addPhotoAtEnd(3,"C");
    gal.print(4);

    string result = gal.searchPhotoById(2);
    if(result != "Not Found"){
        cout<< "search the photo by " << result << endl;
    }
    else{
        cout<<"photo is not present "<< result << endl;
    }


    gal.removePhotoById(2);
    gal.print(4);
}
