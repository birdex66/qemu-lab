directLiteral:
	gcc -O0 -DVER=0 exec_whoami.c -o exec_whoami
childReadsLiteral:
	gcc -O0 -DVER=1 exec_whoami.c -o exec_whoami
parentReadsLiteral:
	gcc -O0 -DVER=2 exec_whoami.c -o exec_whoami
stackCopy:
	gcc -O0 -DVER=3 exec_whoami.c -o exec_whoami
clean:
	rm ./exec_whoami