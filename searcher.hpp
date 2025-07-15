#include "index.hpp"
#include <algorithm>
#include <json/json.h>

const std::string pure = "./asset/pure/pure.txt";

class Searcher{
    private:
        Index* _index;
    public:
        Searcher(){
            _index = Index::get();
            _index->BuildIndex(pure);
        }
        std::string Summary(const std::string &body,const std::string &key_word)
        {
            // int index = body.find(key_word);
            // if(index == std::string::npos){
            //     return "";
            // }
            // int start = index < 50 ? 0 : index-50;
            // int end = index + 100 < body.size() ? index + 100 : body.size()-1; 
            auto iter = std::search(body.begin(),body.end(),key_word.begin(),key_word.end(),[](char a,char b){
                return tolower(a) == tolower(b);
            });
            if(iter == body.end()){
                return "Null";
            }
            auto start = iter - 50 < body.begin()?body.begin():iter - 50;
            auto end = iter + 100 > body.end()?body.end():iter + 50;
            std::string summary(start,end); 
            return std::move(summary);
        }
        void search(const std::string& query,std::string* respon){
            std::vector<std::string> words;
            JiebaUtil::CutString(query,&words);
            std::vector<InvertedDoc> iDocs;
            for(const auto& word:words){
                auto v = _index->GetInvertedDocs(word);
                if(v==nullptr){
                    continue;
                }
                iDocs.insert(iDocs.end(),v->begin(),v->end());
            }
            //根据权重排序
            std::sort(iDocs.begin(),iDocs.end(),[](const InvertedDoc& d1,const InvertedDoc& d2){
                return d1._weight > d2._weight;
            });

            Json::Value root;
            for(const auto& d:iDocs){
                Doc* doc = _index->GetDoc(d._id);
                if(doc==nullptr){
                    continue;
                }
                Json::Value j;
                j["title"] = doc->_title;
                j["summary"] = Summary(doc->_body,d._word);
                j["url"] = doc->_url;
                root.append(j);
            }
            Json::StyledWriter writer;
            *respon = writer.write(root);
        }
};