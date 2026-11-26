{
	printf 'FOOBAR\r\n'
	printf 'PASS\r\n'
	printf 'PASS wrongpass\r\n'
	printf 'PASS secret\r\n'
	printf 'PASS\r\n'
} | nc -N 127.0.0.1 6667
