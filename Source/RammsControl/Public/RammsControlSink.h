// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "RammsControlTypes.h"
#include "RammsControlSink.generated.h"

UINTERFACE(BlueprintType, MinimalAPI)
class URammsControlSink : public UInterface
{
	GENERATED_BODY()
};

/**
 * Where control commands go. Every input source — a keyboard/gamepad input
 * map, a touch panel, a Remote Control call, an autonomy client — drives the
 * robot through this, by control Id, and says who it is; the sink arbitrates
 * (an external source holds an axis over local input for a timeout) and
 * routes to whatever implements the control.
 *
 * Return values are honest: false means the command was not applied (unknown
 * Id, held by a higher-priority source, the backend can't do it).
 */
class RAMMSCONTROL_API IRammsControlSink
{
	GENERATED_BODY()

public:
	/** Set a Continuous / Position / Velocity control's value (clamped to its range). */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Ramms|Control")
	bool SetAxis(FName Id, float Value, ERammsControlSource Source);

	/** Fire an Action control, or step an Enum one to its next choice where
	 *  its owner offers that (drive.mode: the next drive mode). */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Ramms|Control")
	bool TriggerAction(FName Id, ERammsControlSource Source);

	/** The source lets go of a control: a Continuous axis springs to its
	 *  default, a Position / Velocity servo may be released (stops holding). */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Ramms|Control")
	bool ReleaseAxis(FName Id, ERammsControlSource Source);

	/** Live value of a control with readback; DefaultValue if unknown. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Ramms|Control")
	float GetAxisValue(FName Id) const;

	/** Which source currently holds a control (Script if none). */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Ramms|Control")
	ERammsControlSource GetAxisOwner(FName Id) const;

	/** The control's current commanded target — a slider's value as opposed to
	 *  the live readback of GetAxisValue. Not necessarily a value that passed
	 *  through this sink: an implementation backed by controllers reports the
	 *  target they are actually holding, including one set on them directly.
	 *  False when there is no target: nothing commanded yet, or released. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Ramms|Control")
	bool GetAxisTarget(FName Id, float& OutTarget) const;

	/** The words a Text control reports now (a status line). False when the
	 *  control is unknown or reports none. A sink with no Text controls need
	 *  not implement it. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Ramms|Control")
	bool GetAxisText(FName Id, FText& OutText) const;

	// --- C++ only: the robot's own controls ------------------------------------

	/**
	 * TriggerAction, pressed at the robot's own controls by Device: a key or a
	 * gamepad button of this process's input, a button of a panel drawn in this
	 * process. Not reflected, so a Blueprint, Remote Control, Python or a
	 * remote tool cannot reach it: the reflected functions above take whatever
	 * source their caller names, and a sink that must know a person is at the
	 * controls (to let only a person undo the stop a person set) asks this
	 * entry instead. The default forwards to TriggerAction; a sink with
	 * nothing to tell apart need not override it.
	 */
	virtual bool TriggerActionAtControls(FName Id, ERammsControlSource Device);

	/** Trigger Id on Sink from the robot's own controls: TriggerActionAtControls
	 *  where Sink implements this interface in C++, TriggerAction where only a
	 *  Blueprint does. False for a null Sink or one that is no control sink. */
	static bool TriggerAtControls(UObject* Sink, FName Id, ERammsControlSource Device);
};
