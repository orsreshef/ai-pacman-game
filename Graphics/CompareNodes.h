#pragma once
#include "PacmanNode.h"

/**
 * CompareNodes class - Comparator for priority queue in A* algorithm
 * Used to maintain min-heap based on F values (lower F = higher priority)
 */
class CompareNodes
{

public:
    /**
     * Comparison operator for priority queue
     * Returns true if pn1 should have lower priority than pn2
     * Since priority_queue is max-heap by default, we return pn1->F > pn2->F
     * to make it behave like a min-heap for A*
     * @param pn1 - first node to compare
     * @param pn2 - second node to compare
     * @return true if pn1 has lower priority (higher F value)
     */
    bool operator()(PacmanNode* pn1, PacmanNode* pn2)
    {
        return pn1->getF() > pn2->getF();
    }
};