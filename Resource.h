#ifndef RESOURCE_H
#define RESOURCE_H
#include "Serializable.h"
#include "AssetController.h"

class Resource : public Serializable
{
public:
	Resource();
	virtual ~Resource();

	//Methods
	virtual void Serialize(std::ostream& _stream);
	virtual void Deserialize(std::istream& _stream);
	virtual void AssignNonDefaultValues();
	virtual void ToString();

	//Members 
 //child classes access only
protected:
	template<class T>
	void SerializePointer(std::ostream& _stream, T* _pointer)
	{
		byte exists = 1;
		if (_pointer != nullptr)
		{
			_stream.write(reinterpret_cast<char*>(&exists), sizeof(exists));
			T::Pool->ReleaseResource(_pointer);
			_pointer->Serialize(_stream);
		}
		else
		{
			exists = 0;
			_stream.write(reinterpret_cast<char*>(&exists), sizeof(exists));

		}
	}

	template<class T>
	void DeserializePointer(std::istream& _stream, T*& _pointer)
	{
		byte exists = 0;
		_stream.read(reinterpret_cast<char*>(&exists), sizeof(exists));
		if (exists == 1)
		{
			_pointer = T::Pool->GetResource();
			_pointer->Deserialize(_stream);

		}
	}
	void SerializeAsset(std::ostream& _stream, Asset* _asset);
	void DeserializeAsset(std::istream& _stream, Asset*& _asset);

private:
};

#endif // !RESOURCE_H
