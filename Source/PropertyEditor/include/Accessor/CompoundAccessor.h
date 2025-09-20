#pragma once
#include "Accessor.h"
#include "Accessor/CompoundAccessor_gen.h"

NIF_T()
class CCompoundAccessor : public CAccessor
{
public:
	virtual Niflect::CNiflectType* GetType() const override { return Niflect::StaticGetType<CCompoundAccessor>(); }

protected:
#ifdef NIFLECTDEV_DECOUPLING_ACCESSOR_AND_TYPE
	virtual bool SaveImpl(Niflect::CNiflectType* type, const Niflect::InstanceType* base, CRwNode* rw) const override
#else
	virtual bool SaveImpl(const InstanceType* base, CRwNode* rw) const override
#endif
	{
#ifdef NIFLECTDEV_DECOUPLING_ACCESSOR_AND_TYPE
#else
		auto type = this->GetOwnerType();
#endif
		for (auto& it : type->GetFields())
		{
			NIFLECT_ASSERT(!it.GetName().empty());
			auto rwField = CreateRwNode();
			if (SaveInstanceToRwNode(it.GetType(), it.GetAddr(base), rwField.Get()))
				AddExistingRwNode(rw, it.GetName(), rwField);
		}
		return true;
	}
#ifdef NIFLECTDEV_DECOUPLING_ACCESSOR_AND_TYPE
	virtual bool LoadImpl(Niflect::CNiflectType* type, Niflect::InstanceType* base, const CRwNode* rw) const override
#else
	virtual bool LoadImpl(InstanceType* base, const CRwNode* rw) const override
#endif
	{
#ifdef NIFLECTDEV_DECOUPLING_ACCESSOR_AND_TYPE
#else
		auto type = this->GetOwnerType();
#endif
		for (auto& it : type->GetFields())
		{
			NIFLECT_ASSERT(!it.GetName().empty());
			if (auto rwField = FindRwNode(rw, it.GetName()))
				LoadInstanceFromRwNode(it.GetType(), it.GetAddr(base), rwField);
		}
		return true;
	}
#ifdef NIFLECTDEV_DECOUPLING_ACCESSOR_AND_TYPE
	virtual bool BuildInstanceNodeImpl(Niflect::CNiflectType* type, CRwInstanceNode* node) const override
#else
	virtual bool BuildInstanceNodeImpl(CRwInstanceNode* node) const override
#endif
	{
#ifdef NIFLECTDEV_DECOUPLING_ACCESSOR_AND_TYPE
#else
		auto type = this->GetOwnerType();
#endif
		for (auto& it : type->GetFields())
		{
			NIFLECT_ASSERT(!it.GetName().empty());
			auto fieldNode = CreateRwInstanceNode();
			if (this->FieldBuildInstanceNode(it, node, fieldNode.Get()))
				node->AddNode(fieldNode);
		}
		return true;
	}

private:
	bool FieldBuildInstanceNode(CField& field, CRwInstanceNode* parent, CRwInstanceNode* node) const
	{
		return node->InitAndBuild(field.GetType(), field.GetAddr(parent->GetBase()), field.GetName(), parent);
	}
};