import json
import unittest
from unittest.mock import Mock

from route_save import report


class RouteSave(unittest.TestCase):
    def setUp(self):
        self.data = {"eventChkInf": [0] * 14, "infTable": [0] * 30, "savedSceneNum": 85,
                     "inventory": {"questItems": 0, "equipment": 0x1100, "items": [255] * 24}}
        self.save = {"version": 1, "fileType": 0, "sections": {"base": {"version": 4, "data": self.data}}}

    def read(self):
        slot = Mock(spec_set=["read_bytes"])
        slot.read_bytes.return_value = json.dumps(self.save).encode()
        return report(slot)["observed"]

    def test_forest_equipment_ownership(self):
        self.data["infTable"][0] = 1
        self.data["inventory"]["equipment"] |= 1
        self.assertEqual(self.read()["R01"], ["Saria greeting", "Kokiri Sword owned"])
        self.data["inventory"]["equipment"] |= 0x10
        self.assertEqual(self.read()["R01"][-1], "Deku Shield owned")

    def test_empty_slot(self):
        rows = self.read()
        self.assertEqual(list(rows), [f"R{i:02}" for i in range(1, 11)])
        self.assertFalse(any(rows.values()))

    def test_songs_and_current_trade_item(self):
        self.data["inventory"]["questItems"] = 0x3F << 6
        self.data["inventory"]["items"][22] = 0x2F
        rows = self.read()
        self.assertEqual(rows["R04"], ["Minuet", "Prelude"])
        self.assertEqual(rows["R05"], ["Bolero"])
        self.assertEqual(rows["R06"], ["Serenade"])
        self.assertEqual(rows["R07"], ["Nocturne"])
        self.assertEqual(rows["R08"], ["Requiem"])
        self.assertEqual(rows["R10"], ["Cojiro"])
        self.data["inventory"]["items"][22] = 0x37
        self.assertEqual(self.read()["R10"], ["Claim Check"])

    def test_flags_are_independent(self):
        self.data["eventChkInf"][2] = 8
        self.data["eventChkInf"][3] = 1 << 10
        self.data["eventChkInf"][11] = 0x8000
        self.data["infTable"][7] = 64
        self.data["infTable"][20] = 14
        self.data["inventory"]["questItems"] = (1 << 18) | (1 << 3)
        self.data["inventory"]["items"][9] = 11
        rows = self.read()
        self.assertEqual(rows["R01"], ["Emerald"])
        self.assertEqual(rows["R02"], ["cavern opened", "guard accepted letter"])
        self.assertEqual(rows["R03"], ["met Ruto", "basement conversation", "Ruto seated", "Jabu fed"])
        self.assertEqual(rows["R04"], [])
        self.assertEqual(rows["R06"], ["Longshot"])
        self.assertEqual(rows["R08"], ["Spirit Medallion"])
        self.assertEqual(rows["R09"], ["Light trial"])

    def test_reject_other_modes_and_partial_saves(self):
        self.save["fileType"] = 1
        with self.assertRaises(ValueError):
            self.read()
        self.save["fileType"] = 0
        self.data["eventChkInf"].pop()
        with self.assertRaises(ValueError):
            self.read()
