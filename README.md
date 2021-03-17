# Si Bawel

Si Bawel distributes data collected and processed on premise via local WiFi or the internet. This is uploaded to Raspberry Pi Zero W.

It only stores the images from which there is motion.

# Installation
```
Boost via sudo apt-get install libboost-all-dev
sudo apt-get install sqlite3 libsqlite3-dev
```

# SQLLite Data Structure
Database `image`
Table `metadata`
- id
- insert_on
- motion level
- storage_available (available/non-available in the storage)
- file_path
