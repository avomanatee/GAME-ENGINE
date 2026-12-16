#ifndef OBJECTPOOL_H
#define OBJECTPOOL_H


#include "StandardIncludes.h"

template<class T>
class ObjectPool
{
public:
	//Constructors / Destructors
	ObjectPool() { m_available.clear(); m_all.clear(); }
	~ObjectPool()
	{
		for (unsigned int count = 0; count < m_all.size(); count++)
		{
			cout << "Deleting pool object: " << typeid(T).name() << endl;
			delete m_all[count];
		}
		m_all.clear();
		m_available.clear();
	}

	//Methods

	T* GetResource()
	{
		if (m_available.size() == 0)
		{
			cout << "Creating new pool object" << typeid(T).name() << endl;
			T* resource = new T();
			m_all.push_back(resource);
			return resource;
		}
		else
		{
			cout << "Reusing existing pool object." << typeid(T).name() << endl;
			T* resource = m_available[0];

			m_available.erase(m_available.begin());
			return resource;
		}

	}

	void ReleaseResource(T* _object)
	{

		m_available.push_back(_object);
	}

private:
	vector<T*> m_available;
	vector<T*> m_all;
};

//unfinished


#endif OBJECTPOOL_H
