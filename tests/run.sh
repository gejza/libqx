#!/bin/bash

for file in ./tests/tst_*
do
	if [ -x "$file" ]
	then
		echo $file
		$file -o $file.xml,junitxml
	fi
done

