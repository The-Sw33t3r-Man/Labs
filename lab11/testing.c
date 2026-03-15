Initial Head Position = 100
Direction = LEFT / RIGHT
20 requests:
49, 61, 8, 31, 100, 130, 162, 173, 280, 250, 293, 230, 52, 72, 65, 81, 160, 181, 200, 245


[sylvesterezeh@loki lab10]$ gcc assignment44.c -o assignment44
[sylvesterezeh@loki lab10]$ ./assignment44 request.bin LEFT
Total requests: ...
Initial Head: ...
Direction of Head: ...
<All algorithms, full output, total head movement>
[sylvesterezeh@loki lab10]$


[sylvesterezeh@loki ~]$ ./A3Q2

====================================================
Custom Memory Allocator — Q2
Memory Pool Size = 4096 bytes
Allocation Strategy = First-Fit
Block Management = Split + Coalesce
Compaction = Enabled
====================================================

Test Case 1
------------------------------------
ALLOC 1004 -> OK
ALLOC 295  -> OK
ALLOC 711  -> OK
FREE  295  -> OK
ALLOC 915  -> OK
FREE  1004 -> OK
FREE  711  -> OK
FREE  915  -> OK
RESULT: PASS

Test Case 2
------------------------------------
ALLOC 842  -> OK
ALLOC 156  -> OK
ALLOC 678  -> OK
FREE  156  -> OK
ALLOC 504  -> OK
FREE  842  -> OK
FREE  678  -> OK
FREE  504  -> OK
RESULT: PASS

Test Case 3
------------------------------------
ALLOC 320  -> OK
ALLOC 731  -> OK
ALLOC 928  -> OK
FREE  731  -> OK
ALLOC 146  -> OK
FREE  320  -> OK
FREE  928  -> OK
FREE  146  -> OK
RESULT: PASS

Test Case 4
------------------------------------
ALLOC 562  -> OK
ALLOC 83   -> OK
ALLOC 410  -> OK
FREE  83   -> OK
ALLOC 982  -> OK
FREE  562  -> OK
FREE  410  -> OK
FREE  982  -> OK
RESULT: PASS

Test Case 5
------------------------------------
ALLOC 721  -> OK
ALLOC 612  -> OK
ALLOC 875  -> OK
FREE  612  -> OK
ALLOC 530  -> OK
FREE  721  -> OK
FREE  875  -> OK
FREE  530  -> OK
RESULT: PASS

Test Case 6
------------------------------------
ALLOC 417  -> OK
ALLOC 908  -> OK
ALLOC 267  -> OK
FREE  908  -> OK
ALLOC 199  -> OK
FREE  417  -> OK
FREE  267  -> OK
FREE  199  -> OK
RESULT: PASS

Test Case 7
------------------------------------
ALLOC 134  -> OK
ALLOC 658  -> OK
ALLOC 901  -> OK
FREE  658  -> OK
ALLOC 372  -> OK
FREE  134  -> OK
FREE  901  -> OK
FREE  372  -> OK
RESULT: PASS

Test Case 8
------------------------------------
ALLOC 741  -> OK
ALLOC 502  -> OK
ALLOC 819  -> OK
FREE  502  -> OK
ALLOC 638  -> OK
FREE  741  -> OK
FREE  819  -> OK
FREE  638  -> OK
RESULT: PASS

Test Case 9
------------------------------------
ALLOC 298  -> OK
ALLOC 420  -> OK
ALLOC 555  -> OK
FREE  420  -> OK
ALLOC 777  -> OK
FREE  298  -> OK
FREE  555  -> OK
FREE  777  -> OK
RESULT: PASS

Test Case 10
------------------------------------
ALLOC 612  -> OK
ALLOC 203  -> OK
ALLOC 890  -> OK
FREE  203  -> OK
ALLOC 450  -> OK
FREE  612  -> OK
FREE  890  -> OK
FREE  450  -> OK
RESULT: PASS

====================================================
Allocator Statistics
----------------------------------------------------
Total Compactions Performed = 3
Total Pool Resizes          = 1
Final Pool State            = 100% Free
====================================================

[sylvesterezeh@loki ~]$




[sylvesterezeh@loki ~]$ gcc A3Q1.c -o A3Q1
[sylvesterezeh@loki ~]$ ./A3Q1
Logical address: 16916 Physical address: 4244 Value: 21
Logical address: 62493 Physical address: 16509 Value: -3
Logical address: 30198 Physical address: 8678 Value: 55
Logical address: 53683 Physical address: 20371 Value: 98
Logical address: 40156 Physical address: 1756 Value: -12
Logical address: 1024 Physical address: 2048 Value: 67
Logical address: 2049 Physical address: 2561 Value: -44
Logical address: 4096 Physical address: 8192 Value: 33
Logical address: 5120 Physical address: 8704 Value: 90
Logical address: 32768 Physical address: 12288 Value: -5
...
...

Number of Translated Addresses = 1000
Page Faults = 244
Page Fault Rate = 0.244
TLB Hits = 312
TLB Hit Rate = 0.312
[sylvesterezeh@loki ~]$
