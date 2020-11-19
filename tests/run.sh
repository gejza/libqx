#!/bin/bash

for file in ./tests/qx*
do
	if [ -x "$file" ]
	then
		echo $file
		$file -o $file.xml,junitxml
	fi
done

