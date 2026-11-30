// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// hashtemplate.h: WWLib's chained hash table keyed by value (Zero Hour's hashtemplate.h without the string key).
// Target facts (retail game.dat): the table is 16 bytes (bucket array at +0, entry table at +4, first free entry at
// +8, size at +0xC); an entry is the next link, the key and the value, so Vector3 to unsigned is 20 bytes.
#pragma once
#ifndef BFME2_HASHTEMPLATE_H
#define BFME2_HASHTEMPLATE_H

// Each key type that goes into a table specializes Get_Hash_Value where the table is used.
template <class Key> class HashTemplateKeyClass
{
public:
	static inline unsigned int Get_Hash_Value(const Key &k);
};

template <class KeyType, class ValueType>
class HashTemplateClass
{
	struct Entry;
public:
	enum
	{
		NIL = -1
	};

	HashTemplateClass(void);
	~HashTemplateClass(void);

	void Insert(const KeyType &s, const ValueType &d);
	ValueType Get(const KeyType &s) const;
	bool Exists(const KeyType &s) const;
	void Remove_All(void);

private:
	HashTemplateClass(const HashTemplateClass &);
	HashTemplateClass &operator=(const HashTemplateClass &);
	static unsigned int Get_Hash_Val(const KeyType &s, const unsigned int hash_array_size);
	void Re_Hash(void);
	int Alloc_Entry(void);

	struct Entry
	{
		int Next;
		KeyType Key;
		ValueType Value;
	};

	int *Hash;
	Entry *Table;
	int First;
	unsigned int Size;
};

template <class KeyType, class ValueType> inline void HashTemplateClass<KeyType, ValueType>::Insert(const KeyType &s, const ValueType &d)
{
	int h;
	h = Alloc_Entry();
	unsigned int hval = Get_Hash_Val(s, Size);
	Table[h].Key = s;
	Table[h].Value = d;
	Table[h].Next = Hash[hval];
	Hash[hval] = h;
}

template <class KeyType, class ValueType> inline void HashTemplateClass<KeyType, ValueType>::Remove_All(void)
{
	for (unsigned int i = 0; i < Size; i++)
	{
		int f = Hash[i];
		if (f != NIL)
		{
			int h = f;
			while (Table[h].Next != NIL)
				h = Table[h].Next;
			Table[h].Next = First;
			First = f;
			Hash[i] = NIL;
		}
	}
}

template <class KeyType, class ValueType> inline ValueType HashTemplateClass<KeyType, ValueType>::Get(const KeyType &s) const
{
	if (Hash) {
		int h = Hash[Get_Hash_Val(s, Size)];
		while (h != NIL)
		{
			if (Table[h].Key == s)
				return Table[h].Value;
			h = Table[h].Next;
		}
	}
	return ValueType(0);
}

template <class KeyType, class ValueType> inline bool HashTemplateClass<KeyType, ValueType>::Exists(const KeyType &s) const
{
	if (Hash) {
		int h = Hash[Get_Hash_Val(s, Size)];
		while (h != NIL)
		{
			if (Table[h].Key == s)
				return true;
			h = Table[h].Next;
		}
	}
	return false;
}

template <class KeyType, class ValueType> inline unsigned int HashTemplateClass<KeyType, ValueType>::Get_Hash_Val(const KeyType &s, const unsigned int hash_array_size)
{
	return HashTemplateKeyClass<KeyType>::Get_Hash_Value(s) & (hash_array_size - 1);
}

template <class KeyType, class ValueType> inline void HashTemplateClass<KeyType, ValueType>::Re_Hash()
{
	unsigned int new_size = Size * 2;
	if (new_size < 4)
		new_size = 4;

	Entry *new_table = new Entry[new_size];
	int *new_hash = new int[new_size];

	int cnt = 0;
	int i;

	for (i = 0; i < (int)new_size; i++)
	{
		new_table[i].Next = NIL;
		new_hash[i] = NIL;
	}

	if (Size)
	{
		for (i = 0; i < (int)Size; i++)
		{
			int h = Hash[i];
			while (h != NIL)
			{
				unsigned int hVal = Get_Hash_Val(Table[h].Key, new_size);
				new_table[cnt].Key = Table[h].Key;
				new_table[cnt].Value = Table[h].Value;
				new_table[cnt].Next = new_hash[hVal];
				new_hash[hVal] = cnt;
				cnt++;
				h = Table[h].Next;
			}
		}
		delete[] Hash;
		delete[] Table;
	}

	for (i = cnt; i < (int)new_size; i++)
		new_table[i].Next = i + 1;
	new_table[new_size - 1].Next = NIL;

	First = cnt;
	Hash = new_hash;
	Table = new_table;
	Size = new_size;
}

template <class KeyType, class ValueType> inline int HashTemplateClass<KeyType, ValueType>::Alloc_Entry()
{
	if (First == NIL)
		Re_Hash();
	int h = First;
	First = Table[First].Next;
	return h;
}

template <class KeyType, class ValueType> inline HashTemplateClass<KeyType, ValueType>::HashTemplateClass() : Hash(0), Table(0), First(NIL), Size(0)
{
}

template <class KeyType, class ValueType> inline HashTemplateClass<KeyType, ValueType>::~HashTemplateClass()
{
	if (Hash)
		delete[] Hash;
	if (Table)
		delete[] Table;
}

#endif
