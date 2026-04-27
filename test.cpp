#include <iostream>
#include <string>
#include <vector>
#include "leveldb/db.h"

int main() {
    leveldb::DB* db;
    leveldb::Options options;
    options.create_if_missing = true;
    
    // THE TRICK: Make the memory buffer tiny (100 KB)
    // This forces LevelDB to flush to disk (Level 0) almost immediately.
    options.write_buffer_size = 100 * 1024; 

    // Open DB
    system("rm -rf /tmp/testdb"); // Start fresh
    leveldb::Status status = leveldb::DB::Open(options, "/tmp/testdb", &db);
    if (!status.ok()) {
        std::cerr << "Failed to open database: " << status.ToString() << std::endl;
        return 1;
    }

    leveldb::WriteOptions write_options;
    leveldb::ReadOptions read_options;
    std::vector<std::pair<std::string, std::string>> results;

    db->Put(write_options, "A", "Apple");
    db->Put(write_options, "B", "Banana");
    db->Put(write_options, "C", "Cherry");
    db->Put(write_options, "D", "Date");
    db->Put(write_options, "E", "Elderberry");
    db->Put(write_options, "F", "Fig");
    db->Put(write_options, "G", "Grape");
    status = db->Scan(read_options, "A", "G", &results);
    
    for (const auto& entry : results) {
        std::cout << "Key: " << entry.first << " | Value: " << entry.second << std::endl;
    }

    std::cout << "\n--- 3. Deleting Range [C, F) ---" << std::endl;
    status = db->DeleteRange(write_options, "C", "F");
    if (!status.ok()) {
        std::cerr << "DeleteRange failed: " << status.ToString() << std::endl;
    } else {
        std::cout << "Delete successful." << std::endl;
    }
    results.clear();
    std::cout << "\n--- 4. Final Scan [A, G) ---" << std::endl;
    status = db->Scan(read_options, "A", "G", &results);
    for (const auto& entry : results) {
        std::cout << "Key: " << entry.first << " | Value: " << entry.second << std::endl;
    }


    // Insert enough keys to easily overflow the 100 KB buffer multiple times
    std::cout << "Inserting 20,000 keys (This will naturally create Level 0 files)..." << std::endl;
    for (int i = 0; i < 20000; i++) {
        db->Put(write_options, "key" + std::to_string(i), "value" + std::to_string(i));
    }

    // Now simply call your manual compaction function!
    // (Note: using FullCompaction() as you named it in your previous code)
    std::cout << "\nTriggering Manual Full Compaction..." << std::endl;
    status = db->ForceFullCompaction();

    if (!status.ok()) {
        std::cerr << "Compaction failed: " << status.ToString() << std::endl;
    }

    delete db;
    return 0;
}