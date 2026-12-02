// FormationAssistant.h: the formation helper subsystem (TheFormationAssistant) and the formations it builds.
// Data\INI\FormationAssistant.ini holds one FormationAssistant block (parseFormationAssistantDefinition): unit
// definitions (an object filter and a preview object per name), formation templates (rows of cells, each cell a
// '|' list of unit definition names) and selection criteria (which template a drag length or a unit count picks).
//
// Target facts:
// - GameEngine::init allocates 0x38 bytes and runs the constructor: SubsystemInterface's constructor, the
//   FormationAssistant vftable, +0x0C cleared, ObjectFilter at +0x20, the Reals +0x24 40, +0x28 50, +0x2C 40,
//   +0x30 0.3, the byte +0x34 cleared, the 16 bytes at +0x10 zeroed, then the filter's applyFilter(KINDOFMASK_NONE).
// - The vftable: slot 0 the deleting destructor, slot 1 init (loads Data\INI\FormationAssistant.ini when the
//   assistant is enabled and sorts the selection criteria), slot 9 reset (clears +0x34), slot 10 update the
//   shared empty body; the others are SubsystemInterface's.
// - The INI field table (parseFormationAssistantDefinition) names the members; ScriptConditions reads
//   +0x34 for PLAYER_ISSUED_FORMATION_ORDER.
// - The tables the INI fills are file statics of FormationAssistant.cpp (four dynamic initializers, in declaration
//   order) and the destructor empties them.
#pragma once
#ifndef BFME2_FORMATIONASSISTANT_H
#define BFME2_FORMATIONASSISTANT_H

#include <list>
#include <vector>
#include "Common/SubsystemInterface.h"
#include "Common/FreelistPool.h"
#include "Common/Coord2D.h"
#include "Common/ICoord2D.h"
#include "GameLogic/ObjectFilter.h"

class Object;
class Player;
class ThingTemplate;
class Coord3D;
class Drawable;
class FormationTemplateRow;
typedef _STL::list<ObjectID, FreelistAllocator<ObjectID> > ObjectIDList;

// The pooled object list the formation functions take (its constructor and destructor use the Object * freelist
// pool).
typedef _STL::list<Object *, FreelistAllocator<Object *> > FormationObjectList;

// One UnitDefinition block: the map value of the unit definition table (8 bytes). Formation template cells point at
// these; FormationUnit keeps the one its object was placed by (InGameUI::updateFormationPreview draws
// its preview object).
struct FormationUnitDefinition
{
	ObjectFilter *m_objectFilter;					// +0x00 ObjectFilter (allocated per definition)
	const ThingTemplate *m_previewObject;			// +0x04 PreviewObject, else DefaultPreviewObject
};

// One member of a built formation (0x20 bytes). The constructor stores the definition, the object's ID and its
// grid cell and clears the offset; Formation::rotate turns the cell into the offset that
// AIGroup::groupMoveToPosition copies into the object (Object +0x414). Copying one runs Coord2D's copy
// constructor (retail keeps an out-of-line copy constructor).
struct FormationUnit
{
	FormationUnit(Object *obj, const FormationUnitDefinition *definition, const ICoord2D &cell);

	const FormationUnitDefinition *m_definition;	// +0x00
	ObjectID m_objectID;							// +0x04 (optimizeUnits swaps them)
	Coord2D m_position;								// +0x08 (never set by FormationAssistant.cpp)
	ICoord2D m_cell;								// +0x10 (InGameUI's preview placement reads it)
	Coord2D m_offset;								// +0x18 (rotated cell, relative to the formation's center)
};
typedef char FormationUnitSize[(sizeof(FormationUnit) == 0x20) ? 1 : -1];

// One placed object of a formation row being built (0x10; createFormation turns the rows into units): the unit
// definition that took it, the object and the cells it covers (getFormationFootprint).
struct FormationRowSlot
{
	// buildFormationRow's resize copies a default slot cleared member by member.
	FormationRowSlot() : m_definition(NULL), m_object(NULL) { m_size.x = 0; m_size.y = 0; }

	const FormationUnitDefinition *m_definition;	// +0x00
	Object *m_object;								// +0x04
	ICoord2D m_size;								// +0x08
};
typedef _STL::vector<FormationRowSlot> FormationRow;
typedef _STL::list<FormationRow> FormationRowList;

// A formation built for a set of objects (0x0C bytes, allocated by FormationAssistant::createFormation,
// destroyed by FormationAssistant::deleteFormation).
class Formation
{
public:
	void rotate(Real angle);
	void optimizeUnits(const Coord3D *pos);			// WorldBuilder's name

	_STL::vector<FormationUnit> m_units;			// +0x00
};

class FormationAssistant : public SubsystemInterface
{
public:
	FormationAssistant();
	virtual ~FormationAssistant();

	virtual void init();							// slot 1
	virtual void reset();							// slot 9
	virtual void update() {}						// slot 10, the shared empty body

	// The switch the assistant's INI loading and template choice test (a file static, set at start); nothing in
	// retail calls these two.
	static void enableFormations();
	static void disableFormations();

	// FormationTranslator: a formation drag may start with this selection.
	Bool canFormSelection(const _STL::list<Drawable *> *selected);
	// ArmyPlacer: the index of the template with this name, -1 when there is none.
	Int getFormationTemplateIndex(NameKeyType name);
	// InGameUI::updateFormationPreview: the template a drag of this length picks for the objects.
	Int selectFormationTemplate(FormationObjectList *objects, Real dragLength);
	// selectFormationTemplate's choice below ActivationDragDistance: by the number of objects.
	Int findFormationTemplateForCount(FormationObjectList *objects);
	// The objects owned by the player that ValidObjectFilter accepts (AIGroup::groupMoveToPosition).
	Bool getValidObjectList(const _STL::list<Object *> *objects, Player *player, FormationObjectList *validObjects);
	// InGameUI::updateFormationPreview: the IDs of the player's selected objects that ValidObjectFilter accepts
	// (WorldBuilder: FormationAssistant::getValidSelectedObjectsForPlayer, FormationAssistant.cpp).
	Bool getValidSelectedObjectsForPlayer(Player *player, ObjectIDList *ids);
	// Places one template row's units from the objects into a new row (createFormation's step).
	Bool buildFormationRow(FormationRowList *rows, const FormationTemplateRow *templateRow, FormationObjectList *objects);
	// A formation of the given template for the objects, ordered by distance to pos when pos is given.
	Formation *createFormation(Int templateIndex, const FormationObjectList *objects, const Coord3D *pos);
	// Called out of line by every user (InGameUI, AIGroup, ArmyPlacer, MoveToFormationGroupOrder).
	void deleteFormation(Formation *formation) { delete formation; }

	const ThingTemplate *m_defaultPreviewObject;	// +0x0C DefaultPreviewObject
	const ThingTemplate *m_facingArrowTemplates[4];	// +0x10 FacingArrowHeadTemplate, +0x14 FacingArrowBodyTemplate,
													// +0x18 FacingArrowBaseTemplate (the constructor zeroes all 16 bytes)
	ObjectFilter m_validObjectFilter;				// +0x20 ValidObjectFilter
	Real m_rowPadding;								// +0x24 RowPadding
	Real m_columnPadding;							// +0x28 ColumnPadding
	Real m_activationDragDistance;					// +0x2C ActivationDragDistance
	Real m_activationTime;							// +0x30 ActivationTime
	Bool m_playerIssuedFormationOrder;				// +0x34 (ScriptConditions PLAYER_ISSUED_FORMATION_ORDER)
};
// SIZE 0x38
typedef char FormationAssistantSize[(sizeof(FormationAssistant) == 0x38) ? 1 : -1];

extern FormationAssistant *TheFormationAssistant;

#endif
