# Si Bawel

Si Bawel distributes data collected and processed on premise via local WiFi or the internet. This is uploaded to Raspberry Pi Zero W.

It only stores the images from which there is motion.

# Installation
```
Boost via sudo apt-get install libboost-all-dev
sudo apt-get install sqlite3 libsqlite3-dev
```

# SQLLite Data Structure
Database `sibawel_db`
Table `metadata`

  - id INTEGER
  - avg_motion_level MEDIUMINT
  - var_motion_level MEDIUMINT
  - first_data_datetime DATETIME
  - last_data_datetime DATETIME
  - insert_on DATETIME DEFAULT
  
Table `properties`
  - id INTEGER
  - property VARCHAR(255)
  - value VARCHAR(255)
 
 ## Properties list
  - xmpp_jid
  - xmpp_pass
  - camera settings...
 
# XMPP Message Structure
 - id : the unique id of the message transaction
 - method (optional) : REST API method (only for request)
 - status (optional) : (only for response)
 - version : the version of this message standard
 - path (optional) : (only for request)
 - {data}...
 
## Request {data} for POST, get_main_data
 - start_date
 - end_date
 