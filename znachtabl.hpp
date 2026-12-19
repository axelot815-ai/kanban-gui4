#pragma once
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>

enum class Status{Backlog, Assigned, InProgress, Blocked, Done};

struct Tablica{
    std::string nam;
    std::string razrab;
    Status stat=Status::Backlog;
    int id=0;
};

inline bool unicalEl(const std::vector<Tablica>& arr,int id){        //есть такой id в списке
    bool r = false;
    for(int i=0;i<arr.size();i++){
        if(id==arr[i].id){
            r=true;
        }
    }
    return r;
}

inline int nuznElenment(const std::vector<Tablica>& arr,int id){        //по id находит номер в списке
    for(int i=0;i<arr.size();i++){
        if(id==arr[i].id){
            return i;
        }
    }
    return -1;
}

inline bool ectRazrab(const std::vector<std::string>& arr,std::string isp_name){
    bool t=false;
    for(int i=0;i<arr.size();i++){
        if(arr[i]==isp_name){
            t=true;
        }
    }
    return t;
}

class znachTabl{
    private:
        std::vector<Tablica> tablica;
        std::vector<std::string> arrRazrab;

    public:
        znachTabl(){
            Tablica t;
            t.nam="новый проект";
            t.id=0;
            t.razrab="не назначен";
            t.stat=Status::Backlog;
            tablica.push_back(t);
        }

        void adRazrab(const std::string& name){
            if(!ectRazrab(arrRazrab,name)){
                arrRazrab.push_back(name);
            }
        }

        void adElement(int new_id,std::string new_nam,std::string new_razrab,Status new_stat){
            if(new_id > 0 and unicalEl(tablica,new_id)==false and ectRazrab(arrRazrab,new_razrab)){
                Tablica t;
                t.nam=new_nam;
                t.id=new_id;
                t.razrab=new_razrab;
                t.stat=new_stat;
                tablica.push_back(t);
            }
        }

        void naznZadach(int isp_id, std::string isp_razrab){
            int j=nuznElenment(tablica,isp_id);
            if(j>=0 and ectRazrab(arrRazrab,isp_razrab) and tablica[j].stat != Status::Done){
                tablica[j].razrab=isp_razrab;
                tablica[j].stat=Status::Assigned;
            }
        }

        void naznStat(int isp_id, Status isp_stat){
            int j=nuznElenment(tablica,isp_id);
            if(j>=0 and isp_stat!=Status::Backlog and tablica[j].stat!=Status::Done){
                tablica[j].stat=isp_stat;
            }
        }

        bool sohranit() const {
            std::ofstream file("doska.txt");
            if (!file) return false;

            zapisatRazrabotchikov(file);
            zapisatZadachi(file);
            file.close();
            return !file.fail();
        }

        bool zagruzit() {
            std::ifstream file("doska.txt");
            std::vector<std::string> developers;
            std::vector<Tablica> tasks;

            if (!prochitatRazrabotchikov(file, developers)) return false;
            if (!prochitatZadachi(file, tasks)) return false;

            file >> std::ws;
            if (!file.eof() || file.bad()) return false;

            // Заменяем доску только после успешного чтения всего файла.
            arrRazrab.swap(developers);
            tablica.swap(tasks);
            return true;
        }

        const std::vector<Tablica>& zadachi() const { return tablica; }
        const std::vector<std::string>& razrabotchiki() const { return arrRazrab; }

    private:
        void zapisatRazrabotchikov(std::ostream& file) const {
            file << arrRazrab.size() << '\n';
            for (const auto& name : arrRazrab)
                file << std::quoted(name) << '\n';
        }

        void zapisatZadachi(std::ostream& file) const {
            file << tablica.size() << '\n';
            for (const auto& task : tablica) {
                file << task.id << ' ' << std::quoted(task.nam) << ' '<< std::quoted(task.razrab) << ' ' << static_cast<int>(task.stat) << '\n';
            }
        }

        static bool prochitatRazrabotchikov(std::istream& file, std::vector<std::string>& names) {
            int count;
            if (!(file >> count) || count < 0) return false;

            for (int i = 0; i < count; ++i) {
                std::string name;
                if (!(file >> std::quoted(name))) return false;
                names.push_back(name);
            }
            return true;
        }

        static bool prochitatZadachi(std::istream& file, std::vector<Tablica>& tasks) {
            int count;
            if (!(file >> count) || count < 0) return false;

            for (int i = 0; i < count; ++i) {
                Tablica task;
                int status;
                file >> task.id >> std::quoted(task.nam) >> std::quoted(task.razrab) >> status;
                if (!file || status < 0 || status > static_cast<int>(Status::Done)) return false;

                task.stat = static_cast<Status>(status);
                tasks.push_back(task);
            }
            return true;
        }
};
