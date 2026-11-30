// PartitionSortTypes.h: the eight-byte (payload, float key) elements the partition manager sorts, and their comparators.
// Target facts (retail game.dat 1.06): S4SortElem8's two comparators (0x00625880, 0x006258B0) are out-of-line
// bodies that compare the float at +4 of each element (less, greater). BfmeSortPair is the same layout passed by value:
// bfmeLinearInsertFloatAscending (0x006259F0) and ...Descending (0x00625A30) shift elements one slot toward the end
// while the pending key sorts before the one under the cursor, then drop the pending element in.
#pragma once
#ifndef BFME2_PARTITIONSORTTYPES_H
#define BFME2_PARTITIONSORTTYPES_H

struct S4SortElem8
{
	unsigned int m_value;		// +0x0
	float m_key;				// +0x4
};

struct S4SortElem8LessCmp
{
	bool operator()(const S4SortElem8 &a, const S4SortElem8 &b) const;		// 0x00625880
};

struct S4SortElem8GreaterCmp
{
	bool operator()(const S4SortElem8 &a, const S4SortElem8 &b) const;		// 0x006258B0
};

struct BfmeSortPair
{
	unsigned int m_value;		// +0x0
	float m_key;				// +0x4
};

struct BfmeSortCompare
{
	bool operator()(const BfmeSortPair &a, const BfmeSortPair &b) const { return a.m_key < b.m_key; }
};

struct BfmeSortCompareDescending
{
	bool operator()(const BfmeSortPair &a, const BfmeSortPair &b) const { return a.m_key > b.m_key; }
};

void bfmeLinearInsertFloatAscending(BfmeSortPair *last, BfmeSortPair pending);		// 0x006259F0
void bfmeLinearInsertFloatDescending(BfmeSortPair *last, BfmeSortPair pending);		// 0x00625A30

#endif
