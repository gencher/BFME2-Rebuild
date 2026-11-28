// Matrix4D.h: SAGE's 4x4 float matrix, sixteen floats in row order.
// operator= is a forced inline: retail expands its self-checked copy both in Inverse and in the
// out-of-line copy constructor, where a plain inline copy stays a call under this library's /O1.
#pragma once
#ifndef BFME2_MATRIX4D_H
#define BFME2_MATRIX4D_H

#include "WWMath/wwinline.h"

class Matrix4D
{
public:
	Matrix4D() {}
	Matrix4D(bool identity);
	WWINLINE Matrix4D &operator=(const Matrix4D &other)
	{
		if (this != &other) {
			m[0] = other.m[0];
			m[1] = other.m[1];
			m[2] = other.m[2];
			m[3] = other.m[3];
			m[4] = other.m[4];
			m[5] = other.m[5];
			m[6] = other.m[6];
			m[7] = other.m[7];
			m[8] = other.m[8];
			m[9] = other.m[9];
			m[10] = other.m[10];
			m[11] = other.m[11];
			m[12] = other.m[12];
			m[13] = other.m[13];
			m[14] = other.m[14];
			m[15] = other.m[15];
		}
		return *this;
	}
	void SetIdentity()
	{
		m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
		m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
		m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
		m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
	}
	float Inverse();

	float m[16];
};

#endif
