#include "Matrix.h"

Matrix::Matrix(int width, int height) {
	w = width;
	h = height;
	data = new double(width * height);
	for (int i = 0; i < width * height; i++) {
		data[i] = 0;
	}
}

Matrix::Matrix(Matrix& other) {
	w = other.w;
	h = other.h;
	data = new double(other.w * other.h);
	for (int i = 0; i < w; i++) {
		for (int j = 0; j < h; j++) {
			setAt(i, j, other.getAt(i, j));
		}
	}
}

Matrix::~Matrix() {
	delete[] data;
}

int Matrix::getIndex(int row, int col){
	int index = row * w + col;
	return data[index];
}

double Matrix::getAt(int row, int col) {
	return data[getIndex(row, col)];
}

void Matrix::setAt(int row, int col, double val) {
	int index = row * w + col;
	data[index] = val;
}

void Matrix::addAt(int row, int col, double val) {
	data[getIndex(row, col)] += val;
}

Matrix Matrix::add(Matrix& other) {
	if (w != other.w || h != other.h) {
		throw "Matrix Size Don't Match";
	}

	Matrix res(w, h);
	for (int i = 0; i < w; i++) {
		for (int j = 0; j < h; j++) {
			res.setAt(i, j, getAt(i, j) + other.getAt(i, j));
		}
	}
	return res;
}

Matrix Matrix::times(Matrix& other) {
	if (w != other.h) {
		throw "Error!";
	}

	Matrix res(other.w, h);
	for (int i = 0; i < h; i++) {
		for (int j = 0; j < other.w; j++) {
			int val = 0;
			for (int k = 0; k < w; k++) {
				val += getAt(i, k) * other.getAt(k, j);
			}
			res.setAt(i, j, val);
		}
	}

	return res;
}









