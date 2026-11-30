// Copyright Epic Games, Inc. All Rights Reserved.

#include "RammsControlSink.h"

bool IRammsControlSink::TriggerActionAtControls(FName Id, ERammsControlSource Device)
{
	UObject* Self = Cast<UObject>(this);
	return Self && Execute_TriggerAction(Self, Id, Device);
}

bool IRammsControlSink::TriggerAtControls(UObject* Sink, FName Id, ERammsControlSource Device)
{
	if (!Sink)
	{
		return false;
	}
	if (IRammsControlSink* Native = Cast<IRammsControlSink>(Sink))
	{
		return Native->TriggerActionAtControls(Id, Device);
	}
	return Sink->GetClass()->ImplementsInterface(URammsControlSink::StaticClass()) && Execute_TriggerAction(Sink, Id, Device);
}
