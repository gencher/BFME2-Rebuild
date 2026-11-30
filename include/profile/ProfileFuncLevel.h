// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// ProfileFuncLevel.h: the function level profiler's public interface (Zero Hour's profile_funclevel.h). Retail is the
// build without HAS_PROFILE: the enumerators return false (Thread::EnumProfile is `xor al,al; ret 8`, EnumThreads folds
// into a shared `xor al,al; ret`), so the result writers that walk threads and ids find nothing. A Thread and an Id are
// one pointer each; their constructors clear it (ProfileResultFileCSV::WriteResults stores zero before each enumeration).
#pragma once
#ifndef BFME2_PROFILEFUNCLEVEL_H
#define BFME2_PROFILEFUNCLEVEL_H

class ProfileFuncLevelTracer;

class ProfileFuncLevel
{
	friend class Profile;
	ProfileFuncLevel(const ProfileFuncLevel &);
	ProfileFuncLevel &operator=(const ProfileFuncLevel &);

public:
	class Id;
	class Thread;

	class IdList
	{
		friend Id;

	public:
		IdList() : m_ptr(0) {}

		bool Enum(unsigned index, Id &id, unsigned *countPtr = 0) const;

	private:
		void *m_ptr;
	};

	class Id
	{
		friend IdList;
		friend Thread;

	public:
		Id() : m_funcPtr(0) {}

		enum
		{
			Total = 0xffffffff
		};

		const char *GetSource() const;
		const char *GetFunction() const;
		unsigned GetAddress() const;
		unsigned GetLine() const;
		unsigned __int64 GetCalls(unsigned frame) const;
		unsigned __int64 GetTime(unsigned frame) const;
		unsigned __int64 GetFunctionTime(unsigned frame) const;
		IdList GetCaller(unsigned frame) const;

	private:
		void *m_funcPtr;
	};

	class Thread
	{
		friend ProfileFuncLevel;

	public:
		Thread() : m_threadID(0) {}

		bool EnumProfile(unsigned index, Id &id) const;
		unsigned GetId() const { return unsigned(m_threadID); }

	private:
		ProfileFuncLevelTracer *m_threadID;
	};

	static bool EnumThreads(unsigned index, Thread &thread);

private:
	ProfileFuncLevel();
	static ProfileFuncLevel Instance;
};

#endif
