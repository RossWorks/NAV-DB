# Navigation Database generation tool
## What is it
This tool is part of the NavSys suite.<br>
Its goal is to generate a Navigation Database for the navigation system to be queried.<br>
From the database, the navigation system shall be able to extract all the info needed to accurately plan and navigate a path around the Earth.
## What it does
the basic functions of this tool are
 - Acquire the info hold by Arinc 424 files
 - Browse those data to let the user inspect the data before final processing
 - Transfer those information into a single, specialized file for the NavSys to query
## How to use it
### Startup
Launch this tool from the terminal, passing as argument a `.ini` file containg settings (see examples).<br>
The Tool will begin reading all files contained in a specified folder.
At the end of the loading phase, the tool allows the user to enter a search key.<br>
`./bin/NavDbDebug.bin ./Settings/Default.ini`
### Search
The Search key must be Upper case (all strings in Db are Uppercase). The Tool will search the Db for any point which ICAO code mach exactly the search key.<br>
When the search is completed, the user is presented with a brief list of the search result. To get a more detailed look of one of the search results, type "#" followed by the number  of the search result to inspect
### Lists browsing by index
The Tool can report 10 element of a given list (VHF,APT, NDB or WPT) when prompted with a `#XXX/NNN` prompt, where XXX is a three chars command such as VHF, NDB or APT and NNN is a number telling the tool where to start fetching results. Examples:<br>
* `#VHF/143`
* `#APT/1543`
* `#NDB/13`
* `#WPT/1213`
### Lists browsing by name
In a similar fashion as the by-index search, the tool can also use a name to produce a list starting from the closest match of a given search key.<br>
The command must be given as `#XXX-SSS` whenre XXX is the type of list (VHF, NDB, AP or WPT) ans SSS is the starting name. Examples:<br>
* `#VHF-TOP`
* `#APT-KLAX`
* `#NDB-AS`
* `#WPT-ANAKI`
### Closing
Just type `QUITNOW` at any time to close the generation tool.

# ICD of generated DB file
## 1. File header

| Field | Type | Size in bytes | Notes |
| :--- | :--- | ---: | :--- |
| ICD version | 2 chars string | 2 | Padded with nul chars |
| Effective date | unsigned int | 4 | The date shall be stored in 4 bytes, from most significant to least significant, as: year (two bytes), month, and day. E. g. 2022\|10\|28 |
| Expiration date | unsigned int | 4 | The date shall be stored in 4 bytes, from most significant to least significant, as: year (two bytes), month, and day. E. g. 2022\|10\|28 |
| CRC32 | unsigned integer | 4 | |
| Database Name | 30 chars string | 30 | Padded with nul chars |
| Number of tables | unsigned char | 1 | |

## 2. Tables indexes

| Field | Type | Size in bytes | Notes |
| :--- | :--- | ---: | :--- |
| Table Type | enumerate | 1 | refer to table type enumerate |
| Table row size | unsigned short | 2 | size of data row in bytes |
| Table length | unsigned int | 4 | number of rows in the table |

## 3. Data tables

### VHF Table content

| Field | Type | Size in bytes | Notes |
| :--- | :--- | ---: | :--- |
| ICAO Code | 4 chars string | 4 | Padded with nul chars |
| Country Code | 2 chars string | 2 | Padded with nul chars |
| Latitude | signed integer | 4 | Value is in Semi-Circles |
| Longitude | signed integer | 4 | Value is in Semi-Circles |
| Frequency | unsigned short integer | 2 | The frequency is expressed tens of kHz, minus 100 MHz |
| Class | enumerate | 1 | Refer to "NAVAID Classification" table |
| DME colocation | boolean | 1 | If 0, the DME Latitude and Longitude are not valid |
| DME Latitude | signed integer | 4 | Value is in Semi-Circles |
| DME Longitude | signed integer | 4 | Value is in Semi-Circles |
| DME Elevation | signed short integer | 2 | A value of -32768 means invalid elevation |
| Assigned variation | signed short integer | 2 | Value in tenth of degree |
| Usage | enumerate | 1 | Refer to "Usage Codes" Table |

### NDB Table content

| Field | Type | Size in bytes | Notes |
| :--- | :--- | ---: | :--- |
| ICAO Code | 4 chars string | 4 | Padded with nul chars |
| Country Code | 2 chars string | 2 | Padded with nul chars |
| Latitude | signed integer | 4 | Value is in Semi-Circles |
| Longitude | signed integer | 4 | Value is in Semi-Circles |
| Frequency | unsigned short integer | 2 | The frequency is expressed tens of Hz |

### WAYPOINTS Table content

| Field | Type | Size in bytes | Notes |
| :--- | :--- | ---: | :--- |
| ICAO Code | 4 chars string | 4 | Padded with nul chars |
| Country Code | 2 chars string | 2 | Padded with nul chars |
| Latitude | signed integer | 4 | Value is in Semi-Circles |
| Longitude | signed integer | 4 | Value is in Semi-Circles |

### AIRPORTS Table content

| Field | Type | Size in bytes | Notes |
| :--- | :--- | ---: | :--- |
| ICAO Code | 4 chars string | 4 | Padded with nul chars |
| Country Code | 2 chars string | 2 | Padded with nul chars |
| Latitude | signed integer | 4 | Value is in Semi-Circles |
| Longitude | signed integer | 4 | Value is in Semi-Circles |
| Elevation | signed short integer | 2 | the minimum representable value means invalid elevation |
| Usage | enumerate | 1 | refer to airport usage table |
| Airport name | 30 chars string | 30 | Padded with nul chars |
| Runway Index Pointer | unsigned integer | 4 | The max representable value flags an invalid pointer |
| Number of runways | unsigned char | 1 | this field is meaningless if the Runway Index pointer is invalid |
| Recommended Navaid Pointer | unsigned integer | 4 | The max representable value flags an invalid pointer |

### RUNWAYS Table content

| Field | Type | Size in bytes | Notes |
| :--- | :--- | ---: | :--- |
| Runway identifier | 4 chars string | 4 | Padded with nul chars |
| Latitude | signed integer | 4 | Value is in Semi-Circles |
| Longitude | signed integer | 4 | Value is in Semi-Circles |
| Elevation | signed short integer | 2 | A value of -32768 means invalid elevation |
| Surface | enumerate | 1 | refer to Surface type table |
| Slope | char | 1 | Value in thenth of degree |
| True orientation | unsigned short integer | 2 | Value is in tenth of degrees |
| Magnetic variation | short integer | 2 | Value is in tenth of degrees |
| Length | unsigned short integer | 2 | length in feet |

## 4. Appendix tables coding values

### Table type codes

| Coding | Value |
| :--- | ---: |
| 0 | VHF navaid |
| 1 | NDB navaid |
| 2 | STD waypoints |
| 3 | Airports |
| 4 | Runways |

### NAVAID Classification

| Coding | Value |
| :--- | ---: |
| 0 | Unknown |
| 1 | VOR |
| 2 | DME |
| 3 | VOR-DME |
| 4 | TACAN |
| 5 | VOR-TACAN |
| 6 | MILITARY TACAN |

### Usage codes

| Coding | Value |
| :--- | ---: |
| 0 | Terminal (< 25 NM) |
| 1 | Low Power (< 40 NM) |
| 2 | High Power (< 130 NM) |
| 3 | Very High Power (> 130 NM) |
| 255 | Out of service |

### Airport usage codes

| Coding | Value |
| :--- | ---: |
| 0 | Civil |
| 1 | Private |
| 2 | Military |
| 3 | Joint |

### Surface type codes

| Coding | Value |
| -|- |
| 0 | Hard |
| 1 | Soft |
| 2 | Water |
| 3 | Undefined |