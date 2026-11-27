#!/bin/bash
# Setup EDK2
cd edk2 &&
git submodule update --init &&
make -C BaseTools &&
cd .. &&
cp -r edk2/Conf ./
