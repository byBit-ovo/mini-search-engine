#pragma once

#include <vector>
#include <unordered_map>
#include <fstream>
#include <string>
#include "Util.hpp"

class Index
{
    typedef struct Doc{
        std::string _title;
        std::string _body;
        std::string _url;
        uint64_t _id;
        Doc(const std::string& title,const std::string& body,const std::string& url):
        _title(title),_body(body),_url(url){}
    }Doc;

    typedef struct InvertedDoc{
        uint64_t _id;
        std::string _word;
        std::string _weight;
    }InvertedDoc;

    private:
        std::vector<Doc> _forwardIndex;
        std::unordered_map<std::string,std::vector<InvertedDoc>> _invertedIndex;
    public:
        Doc* GetDoc(uint64_t id){
            if(id<=_forwardIndex.size()){
                return nullptr;
            }
            return &_forwardIndex[id];
        }
        std::vector<InvertedDoc>* GetInvertedDocs(const std::string& key){
            auto iter = _invertedIndex.find(key);
            if(iter==_invertedIndex.end()){
                return nullptr;
            }
            return &(iter->second);
        }

        bool BuildIndex(const std::string& src)
        {
            std::string line;
            std::ifstream ifs(src,std::ios::binary);
            const std::string sep = "\3";
            if(!ifs.is_open()){
                return false;
            }
            while(std::getline(ifs,line))
            {
                std::vector<std::string> elements;
                Util::Split(line,sep,&elements);
                if(elements.size()!=3){
                    continue;
                }
                Doc doc(elements[0],elements[1],elements[2]);
                if(BuildForwardIndex(doc))
                {
                    BuildInvertDoc(doc);
                }
            }
        }
    private:
        bool BuildForwardIndex(Doc& doc)
        {
            doc._id = _forwardIndex.size();
            _forwardIndex.push_back(doc);
            return true;
        }
        bool BuildInvertDoc(const Doc& doc)
        {

        }

};