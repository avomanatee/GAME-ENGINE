#include "StackAllocator.h"
#include "StandardIncludes.h"
#include <iostream> //For some reason it does not take it from StandardIncludes.h

StackAllocator::StackAllocator()
{
	ClearMemory();
}

StackAllocator::~StackAllocator()
{
	ClearMemory();
}

void StackAllocator::AllocateStack(unsigned int _stackSizeBytes)
{
	m_stackStart = new unsigned char[_stackSizeBytes];
	memset(m_stackStart, 0, _stackSizeBytes);
	m_stackPosition = m_stackStart;
	m_stackEnd = m_stackStart + _stackSizeBytes;
}

unsigned char* StackAllocator::GetMemory(unsigned int _sizeBytes)
{
	unsigned char* hold = m_stackPosition;
	if (m_stackPosition + _sizeBytes <= m_stackEnd)
	{
		m_stackPosition += _sizeBytes;
		return hold;
	}
	return nullptr;
}

void StackAllocator::Mark()
{
	m_marker = m_stackPosition;
}

void StackAllocator::FreeToMarker()
{
	m_stackPosition = m_marker;
	*m_stackPosition = 0;
}

void StackAllocator::ClearMemory()
{

	m_marker = nullptr;
	m_stackStart = nullptr;
	m_stackPosition = nullptr;
	m_stackEnd = nullptr;
}