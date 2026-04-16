#include <iostream>
#include <string>
#include "leveldb/db.h"
#include <vector>


int main() {
leveldb::DB* db;
leveldb::Options options;
options.create_if_missing = true;
leveldb::Status status = leveldb::DB::Open(options, "/tmp/testdb", &db);
if (!status.ok()) {
std::cerr << "Failed to open database: " << status.ToString() <<
std::endl;
return 1;
}
leveldb::WriteOptions write_options;
leveldb::ReadOptions read_options;
// Put
db->Put(write_options, "a", "apple");
db->Put(write_options, "b", "banana");
db->Put(write_options, "c", "cherry");
db->Put(write_options, "d", "date");
db->Put(write_options, "e", "elderberry");
db->Put(write_options, "f", "elderberry");
db->Put(write_options, "g", "elderberry");


std::vector<std::pair<std::string, std::string>> results;
status = db->Scan(read_options, "b", "e", &results);
if(status.ok()){
    for (const auto& entry : results) {
            std::cout << "Key: " << entry.first << " | Value: " << entry.second << std::endl;
        }

}

// Get
std::string value;
status = db->Get(read_options, "a", &value);
if (status.ok()) {
std::cout << "key1 => " << value << std::endl;
}


// Delete
// db->Delete(write_options, "b");
status = db->DeleteRange(write_options, "a", "e");
status = db->Scan(read_options, "a", "g", &results);
if(status.ok()){
    for (const auto& entry : results) {
            std::cout << "Key: " << entry.first << " | Value: " << entry.second << std::endl;
        }

}


delete db;
return 0;
}
