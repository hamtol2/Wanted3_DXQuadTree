#include "TriangleDemoLevel.h"
#include "Actor/TriangleActor.h"

TriangleDemoLevel::TriangleDemoLevel()
{
	AddActor(new TriangleActor());
}