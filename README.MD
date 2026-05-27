This is a str to u32 id hash map;
It uses SysV hash style chaining (I have a bucket array that stores head idx of each bucket chain, and a separete slot arr for entries);
bucket arr is spare but slot arr is compact because insertion only pushes in it just like a vector;
currently deletion is tombstone but i will fix this with reuse;
each entry's slot idx is guaranteed to be stable before explicit compaction/rehash;
when lookup the hashing lookup is supposed to be done once and then for the rest of the operations ypu dont lookup again you just operate on the handle directly;
