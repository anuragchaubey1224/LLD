// simple factory pattern

// document Export Example

#include <iostream>
#include <memory>
#include <string>

using namespace std;

// enum class to store the document types (to avoid the typos)
enum class DocumentType{
    PDF,
    WORD,
    EXCEL
};

// 1. Product Interface (abstract base class)
class Document{
    public:
        virtual ~Document() = default;
        virtual void exportFile(const string& content) const = 0;
};

// 2. Concrete products
class PDFDocument : public Document{
    public:
        void exportFile(const string& content) const override{
            cout<<"[PDF Document] : "<<content<<endl;
        }
};

class WordDocument : public Document{
    public:
        void exportFile(const string& content) const override{
            cout<<"[Word Document] : "<<content<<endl;
        }
};

class ExcelDocument : public Document{
    public:
        void exportFile(const string& content) const override{
            cout<<"[Excel Document] : "<<content<<endl;
        }
};


// 3. Simple Factory class
class DocumentFactory{
    public:
        static unique_ptr<Document> createDocument(DocumentType type){
            switch(type){
                case DocumentType::PDF:
                    return make_unique<PDFDocument>();
                
                case DocumentType::WORD:
                    return make_unique<WordDocument>();
                
                case DocumentType::EXCEL:
                    return make_unique<ExcelDocument>();
                
                default:
                    return nullptr;
            }
        }
};


// client interface
int main(){
    auto doc1 = DocumentFactory::createDocument(DocumentType::PDF);
    auto doc2 = DocumentFactory::createDocument(DocumentType::WORD);

if(doc1)
    doc1->exportFile("Monthly sales report");

if(doc2)
    doc2->exportFile("Monthly sales report");

    return 0;
}
